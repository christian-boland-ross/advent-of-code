#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <cmath>
#include <iomanip>
#include <algorithm>

using namespace std;

const double EPSILON = 1e-9;

// Gaussian elimination to reduced row echelon form
vector<int> gaussianElimination(vector<vector<double>>& matrix, int variables)
{
    int rows = matrix.size();
    int columns = variables + 2;

    int pivotRow = 0;

    vector<int> pivotRows(variables, -1);

    for (int col = 0; col < variables && pivotRow < rows; col++)
    {
        // Find the largest available pivot
        int bestRow = pivotRow;

        for (int r = pivotRow + 1; r < rows; r++)
        {
            if (abs(matrix[r][col]) > abs(matrix[bestRow][col]))
            {
                bestRow = r;
            }
        }

        // No usable pivot
        if (abs(matrix[bestRow][col]) < EPSILON)
            continue;

        // Swap rows
        swap(matrix[pivotRow], matrix[bestRow]);

        // Normalise pivot row
        double pivot = matrix[pivotRow][col];

        for (int c = 0; c < columns; c++)
        {
            matrix[pivotRow][c] /= pivot;
        }

        // Eliminate pivot column from every other row
        for (int r = 0; r < rows; r++)
        {
            if (r == pivotRow)
                continue;

            double factor = matrix[r][col];

            if (abs(factor) < EPSILON)
                continue;

            for (int c = 0; c < columns; c++)
            {
                matrix[r][c] -= factor * matrix[pivotRow][c];
            }
        }

        pivotRows[col] = pivotRow;
        pivotRow++;
    }

    return pivotRows;
}

int main()
{
    ifstream input("input.txt");

    if (!input.is_open())
    {
        cerr << "Could not open input.txt" << endl;
        return 1;
    }

    vector<pair<string, string>> instructions;
    unordered_set<string> definedNames;
    unordered_set<string> names;

    string line;

    while (getline(input, line))
    {
        size_t space = line.find(' ');

        if (space == string::npos)
            continue;

        string name = line.substr(0, space);
        string instruction = line.substr(space + 4);

        instructions.emplace_back(name, instruction);
        definedNames.insert(name);
        names.insert(name);

        // Find referenced locations
        if (instruction.substr(0, 8) == "between ")
        {
            size_t andPos = instruction.find(" and ");

            names.insert(instruction.substr(8, andPos - 8));
            names.insert(instruction.substr(andPos + 5));
        }
        else if (instruction.find("from ") != string::npos)
        {
            size_t fromPos = instruction.find("from ");

            names.insert(instruction.substr(fromPos + 5));
        }
    }

    // Assign variable indices
    unordered_map<string, int> index;

    int variables = 0;

    for (const string& name : names)
    {
        index[name] = variables++;
    }

    // Build the augmented matrix, keeping every instruction as an equation.
    vector<vector<double>> matrix(
        instructions.size(),
        vector<double>(variables + 2, 0)
    );

    for (int r = 0; r < static_cast<int>(instructions.size()); r++)
    {
        const auto& [name, instruction] = instructions[r];

        if (instruction.substr(0, 2) == "at")
        {
            size_t comma = instruction.find(',');

            matrix[r][index.at(name)] += 1;
            matrix[r][variables] = stod(instruction.substr(3, comma - 3));
            matrix[r][variables + 1] = stod(instruction.substr(comma + 1));
        }
        else if (instruction.find("from ") != string::npos)
        {
            size_t comma = instruction.find(',');
            size_t fromPos = instruction.find("from ");

            double xOffset = stod(instruction.substr(0, comma));

            double yOffset = stod(
                instruction.substr(comma + 1, fromPos - comma - 1)
            );

            string otherName = instruction.substr(fromPos + 5);

            matrix[r][index.at(name)] += 1;
            matrix[r][index.at(otherName)] -= 1;
            matrix[r][variables] = xOffset;
            matrix[r][variables + 1] = yOffset;
        }
        else if (instruction.substr(0, 8) == "between ")
        {
            size_t andPos = instruction.find(" and ");

            string name1 = instruction.substr(8, andPos - 8);
            string name2 = instruction.substr(andPos + 5);

            matrix[r][index.at(name)] += 2;
            matrix[r][index.at(name1)] -= 1;
            matrix[r][index.at(name2)] -= 1;
        }
    }

    vector<int> pivotRows = gaussianElimination(matrix, variables);
    int xRow = pivotRows[index.at("X")];
    cout << matrix[xRow][variables] << "," << matrix[xRow][variables + 1] << endl;
}