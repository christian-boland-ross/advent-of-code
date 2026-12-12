#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct Range
{
    long long first;
    long long last;
};

struct Instruction
{
    bool addsToAccumulator;
    long long value;
    bool conditional = false;
    char conditionOperator = '\0';
    long long conditionValue = 0;
};

vector<Range> mergeRanges(vector<Range> ranges)
{
    sort(ranges.begin(), ranges.end(), [](const Range& left, const Range& right)
    {
        return left.first < right.first;
    });

    vector<Range> merged;
    for (const Range& range : ranges)
    {
        if (merged.empty() ||
            (range.first > merged.back().last &&
             (merged.back().last == numeric_limits<long long>::max() ||
              range.first != merged.back().last + 1)))
        {
            merged.push_back(range);
        }
        else if (range.last > merged.back().last)
        {
            merged.back().last = range.last;
        }
    }

    return merged;
}

vector<Range> filterByCondition(const vector<Range>& ranges, char op,
                                long long condition, bool conditionIsTrue)
{
    vector<Range> filtered;
    for (const Range& range : ranges)
    {
        long long first = range.first;
        long long last = range.last;

        if (op == '<')
        {
            if (conditionIsTrue)
            {
                if (first < condition)
                    filtered.push_back({first, min(last, condition - 1)});
            }
            else if (last >= condition)
            {
                filtered.push_back({max(first, condition), last});
            }
        }
        else
        {
            if (conditionIsTrue)
            {
                if (last > condition)
                    filtered.push_back({max(first, condition + 1), last});
            }
            else if (first <= condition)
            {
                filtered.push_back({first, min(last, condition)});
            }
        }
    }

    return filtered;
}

vector<Range> invert(const vector<Range>& ranges, const Instruction& instruction)
{
    vector<Range> inverted;
    for (const Range& range : ranges)
    {
        if (instruction.addsToAccumulator)
        {
            inverted.push_back({range.first - instruction.value,
                                range.last - instruction.value});
        }
        else
        {
            inverted.push_back({instruction.value - range.last,
                                instruction.value - range.first});
        }
    }

    return inverted;
}

int main()
{
    ifstream input("input.txt");
    if (!input)
    {
        cerr << "Could not open input.txt" << endl;
        return 1;
    }

    vector<Instruction> instructions;
    string line;
    while (getline(input, line))
    {
        stringstream parser(line);
        string accumulator, equals, leftOperand, operation;
        parser >> accumulator >> equals >> leftOperand >> operation;

        if (!parser || accumulator != "acc" || equals != "=")
        {
            cerr << "Invalid instruction: " << line << endl;
            return 1;
        }

        Instruction instruction;
        instruction.addsToAccumulator = leftOperand == "acc";

        if (instruction.addsToAccumulator)
        {
            if (operation != "+")
            {
                cerr << "Invalid instruction: " << line << endl;
                return 1;
            }
            if (!(parser >> instruction.value))
            {
                cerr << "Invalid instruction: " << line << endl;
                return 1;
            }
        }
        else
        {
            if (operation != "-")
            {
                cerr << "Invalid instruction: " << line << endl;
                return 1;
            }
            instruction.value = stoll(leftOperand);
            string rightOperand;
            parser >> rightOperand;
            if (rightOperand != "acc")
            {
                cerr << "Invalid instruction: " << line << endl;
                return 1;
            }
        }

        string ifKeyword;
        if (parser >> ifKeyword)
        {
            string conditionAccumulator, comparison;
            if (ifKeyword != "if" ||
                !(parser >> conditionAccumulator >> comparison >> instruction.conditionValue) ||
                conditionAccumulator != "acc" ||
                (comparison != "<" && comparison != ">"))
            {
                cerr << "Invalid instruction: " << line << endl;
                return 1;
            }

            instruction.conditional = true;
            instruction.conditionOperator = comparison[0];
        }

        instructions.push_back(instruction);
    }

    vector<Range> possibleValues = {{2026, 2026}};
    for (auto instruction = instructions.rbegin(); instruction != instructions.rend(); ++instruction)
    {
        vector<Range> previousValues;
        if (instruction->conditional)
        {
            vector<Range> unchanged = filterByCondition(
                possibleValues, instruction->conditionOperator,
                instruction->conditionValue, false);
            vector<Range> changedInputs = filterByCondition(
                invert(possibleValues, *instruction),
                instruction->conditionOperator,
                instruction->conditionValue, true);

            previousValues.insert(previousValues.end(), unchanged.begin(), unchanged.end());
            previousValues.insert(previousValues.end(), changedInputs.begin(), changedInputs.end());
        }
        else
        {
            previousValues = invert(possibleValues, *instruction);
        }

        possibleValues = mergeRanges(previousValues);
    }

    unsigned long long count = 0;
    for (const Range& range : possibleValues)
    {
        unsigned long long rangeSize = static_cast<unsigned long long>(range.last) -
                                       static_cast<unsigned long long>(range.first);
        if (rangeSize == numeric_limits<unsigned long long>::max())
        {
            cerr << "The number of matching location IDs is too large to represent" << endl;
            return 1;
        }
        ++rangeSize;
        if (rangeSize > numeric_limits<unsigned long long>::max() - count)
        {
            cerr << "The number of matching location IDs is too large to represent" << endl;
            return 1;
        }
        count += rangeSize;
    }

    cout << count << endl;
}
