#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>

using namespace std;

using Coordinates = pair<int, int>;

Coordinates findLocation(const string& name, const unordered_map<string, string>& instructions)
{
    const string& instruction = instructions.at(name);

    if (instruction[0] == 'a') //at coordinates
    {
        size_t comma = instruction.find(',');
        int x = stoi(instruction.substr(3, comma - 3));
        int y = stoi(instruction.substr(comma + 1));

        return {x, y};
    }
    else if (instruction[0] == 'b') //between two locations
    {
        size_t andPos = instruction.find(" and ");

        string name1 = instruction.substr(8, andPos - 8);
        string name2 = instruction.substr(andPos + 5);

        Coordinates loc1 = findLocation(name1, instructions);
        Coordinates loc2 = findLocation(name2, instructions);

        return {
            (loc1.first + loc2.first) / 2,
            (loc1.second + loc2.second) / 2
        };
    }
    else // offset
    {
        size_t comma = instruction.find(',');
        size_t fromPos = instruction.find("from ");

        int xOffset = stoi(instruction.substr(0, comma));
        int yOffset = stoi(instruction.substr(comma + 1, fromPos - comma - 1));

        string name = instruction.substr(fromPos + 5);

        Coordinates loc = findLocation(name, instructions);

        return {
            loc.first + xOffset,
            loc.second + yOffset
        };
    }
}

int main()
{
    ifstream input("input.txt");

    unordered_map<string, string> instructions;
    string line;

    while (getline(input, line))
    {
        size_t space = line.find(' ');
        instructions[line.substr(0, space)] = line.substr(space + 4);
    }

    Coordinates shovel = findLocation("SHOVEL", instructions);

    cout << shovel.first << ',' << shovel.second << endl;
}