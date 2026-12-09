#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

vector<vector<char>> mainboard;

const int UP    = 1;
const int DOWN  = 2;
const int LEFT  = 4;
const int RIGHT = 8;

int getConnections(char tile)
{
    switch (tile)
    {
        case '|': return UP | DOWN;
        case '-': return LEFT | RIGHT;
        case 'F': return DOWN | RIGHT;
        case '7': return DOWN | LEFT;
        case 'L': return UP | RIGHT;
        case 'J': return UP | LEFT;
        default: return 0;
    }
}

long long getPrintTime(char tile, int x, int y)
{
    long long baseTime = 0;

    switch (tile)
    {
        case '|': baseTime = 2; break;
        case '-': baseTime = 3; break;
        case 'F': baseTime = 5; break;
        case '7': baseTime = 7; break;
        case 'L': baseTime = 11; break;
        case 'J': baseTime = 13; break;
        default: return 0;
    }

    long long positionFactor = 1LL + y + (x * 1000LL);

    return baseTime * positionFactor;
}

bool validShape(int x, int y, int shape)
{
    int directions[4] = {UP, DOWN, LEFT, RIGHT};

    int dx[4] = {0, 0, -1, 1};
    int dy[4] = {-1, 1, 0, 0};

    int opposite[4] = {DOWN, UP, RIGHT, LEFT};

    for (int i = 0; i < 4; i++)
    {
        int nx = x + dx[i];
        int ny = y + dy[i];

        bool connects = shape & directions[i];

        // Outside board
        if (ny < 0 || ny >= (int)mainboard.size() ||
            nx < 0 || nx >= (int)mainboard[ny].size())
        {
            if (connects)
                return false;

            continue;
        }

        char neighbour = mainboard[ny][nx];

        // Obstruction
        if (neighbour == '#')
        {
            if (connects)
                return false;

            continue;
        }

        if (neighbour == '.')
            continue;

        int neighbourConnections = getConnections(neighbour);

        bool neighbourConnects = neighbourConnections & opposite[i];

        if (connects != neighbourConnects)
            return false;
    }

    return true;
}

char getShapeFromConnections(int connections)
{
    switch (connections)
    {
        case UP | DOWN: return '|';
        case LEFT | RIGHT: return '-';
        case DOWN | RIGHT: return 'F';
        case DOWN | LEFT: return '7';
        case UP | RIGHT: return 'L';
        case UP | LEFT: return 'J';
        default: return '.';
    }
}

long long deduceMainBoard()
{
    bool changed = true;

    // Keep making passes until no more tiles can be deduced.
    while(changed)
    {
        changed = false;

        for (int y = 0; y < (int)mainboard.size(); y++)
        {
            for (int x = 0; x < (int)mainboard[y].size(); x++)
            {
                if (mainboard[y][x] != '.')
                    continue;

                vector<int> possibleShapes = {
                    UP | DOWN,
                    LEFT | RIGHT,
                    DOWN | RIGHT,
                    DOWN | LEFT,
                    UP | RIGHT,
                    UP | LEFT
                };

                vector<int> validShapes;

                for (int shape : possibleShapes)
                {
                    if (validShape(x, y, shape))
                    {
                        validShapes.push_back(shape);
                    }
                }

                if (validShapes.size() == 1)
                {
                    mainboard[y][x] =
                        getShapeFromConnections(validShapes[0]);

                    changed = true;
                }
            }
        }
    }

    long long totalTime = 0;

    for (int y = 0; y < (int)mainboard.size(); y++)
    {
        for (int x = 0; x < (int)mainboard[y].size(); x++)
        {
            totalTime += getPrintTime(mainboard[y][x], x, y);
        }
    }

    return totalTime;
}

int main()
{
    ifstream input("input.txt");

    string line;
    while (getline(input, line))
    {
        mainboard.push_back(vector<char>(line.begin(), line.end()));
    }

    cout << deduceMainBoard() << endl;
}