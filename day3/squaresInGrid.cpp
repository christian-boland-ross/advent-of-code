#include <iostream>
#include <fstream>
#include <vector>

using namespace std;

int main()
{
    constexpr int width = 141;
    constexpr int height = 141;

    ifstream input("input.txt");

    bool grid[height][width] = {};
    vector<vector<int>> rows(height);

    int x = 0;
    int y = 0;
    char c;

    while (input >> c)
    {
        if (c == '#')
        {
            grid[y][x] = true;
            rows[y].push_back(x);
        }

        x++;

        if (x == width)
        {
            x = 0;
            y++;
        }
    }

    int squares = 0;

    for (int y = 0; y < height; y++)
    {
        const auto& row = rows[y];

        for (size_t i = 0; i < row.size(); i++)
        {
            for (size_t j = i + 1; j < row.size(); j++)
            {
                int x1 = row[i];
                int x2 = row[j];

                int diff = x2 - x1;
                int bottomY = y + diff;

                if (bottomY >= height)
                    continue;

                if (grid[bottomY][x1] && grid[bottomY][x2])
                    squares++;
            }
        }
    }

    cout << squares << '\n';
}