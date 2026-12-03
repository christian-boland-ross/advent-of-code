#include <iostream>
#include <fstream>
#include <vector>
#include <set>
#include <array>
#include <algorithm>

using namespace std;

int main()
{
    constexpr int width = 141;
    constexpr int height = 141;

    ifstream input("input.txt");

    bool grid[height][width] = {};
    vector<pair<int, int>> coords;

    int x = 0;
    int y = 0;
    char c;

    while (input >> c)
    {
        if (c == '#')
        {
            grid[y][x] = true;
            coords.push_back({x, y});
        }

        x++;

        if (x == width)
        {
            x = 0;
            y++;
        }
    }

    int squares = 0;

    set<array<pair<int, int>, 4>> found;

    for (size_t i = 0; i < coords.size(); i++)
    {
        for (size_t j = i + 1; j < coords.size(); j++)
        {
            int x1 = coords[i].first;
            int y1 = coords[i].second;

            int x2 = coords[j].first;
            int y2 = coords[j].second;

            int dx = x2 - x1;
            int dy = y2 - y1;

            for (int direction : {-1, 1})
            {
                int rx = -dy * direction;
                int ry = dx * direction;

                int x3 = x1 + rx;
                int y3 = y1 + ry;

                int x4 = x2 + rx;
                int y4 = y2 + ry;

                if (x3 < 0 || x3 >= width ||
                    x4 < 0 || x4 >= width ||
                    y3 < 0 || y3 >= height ||
                    y4 < 0 || y4 >= height)
                    continue;

                if (!grid[y3][x3] || !grid[y4][x4])
                    continue;

                array<pair<int, int>, 4> square = {{
                    {x1, y1},
                    {x2, y2},
                    {x3, y3},
                    {x4, y4}
                }};

                sort(square.begin(), square.end());

                if (found.insert(square).second)
                    squares++;
            }
        }
    }

    cout << squares << '\n';
}