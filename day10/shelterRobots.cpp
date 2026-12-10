#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>
#include <limits>

using namespace std;

struct Point
{
    int row;
    int col;
};

static vector<int> distancesToShelters(
    const vector<string>& maze,
    const Point& robot,
    const vector<Point>& shelters)
{
    int height = static_cast<int>(maze.size());
    int width = static_cast<int>(maze[0].size());
    vector<vector<int>> distance(height, vector<int>(width, -1));
    queue<Point> pending;

    pending.push(robot);
    distance[robot.row][robot.col] = 0;

    const int rowDelta[] = {-1, 1, 0, 0};
    const int colDelta[] = {0, 0, -1, 1};

    while(!pending.empty())
    {
        Point current = pending.front();
        pending.pop();

        for(int direction = 0; direction < 4; ++direction)
        {
            int nextRow = current.row + rowDelta[direction];
            int nextCol = current.col + colDelta[direction];

            if(nextRow < 0 || nextRow >= height ||
               nextCol < 0 || nextCol >= width ||
               maze[nextRow][nextCol] == '#' ||
               distance[nextRow][nextCol] != -1)
            {
                continue;
            }

            distance[nextRow][nextCol] = distance[current.row][current.col] + 1;
            pending.push({nextRow, nextCol});
        }
    }

    vector<int> result(shelters.size(), -1);
    for(size_t shelterIndex = 0; shelterIndex < shelters.size(); ++shelterIndex)
    {
        const Point& shelter = shelters[shelterIndex];
        result[shelterIndex] = distance[shelter.row][shelter.col];
    }
    return result;
}

static long long minimumMazeMoves(const vector<string>& maze)
{
    vector<Point> robots;
    vector<Point> shelters;

    for(size_t row = 0; row < maze.size(); ++row)
    {
        for(size_t col = 0; col < maze[row].size(); ++col)
        {
            if(maze[row][col] == '@')
            {
                robots.push_back({static_cast<int>(row), static_cast<int>(col)});
            }
            else if(maze[row][col] == 'S')
            {
                shelters.push_back({static_cast<int>(row), static_cast<int>(col)});
            }
        }
    }

    if(robots.size() != shelters.size())
    {
        return -1;
    }

    const long long infinity = numeric_limits<long long>::max() / 4;
    size_t shelterCount = shelters.size();
    vector<vector<long long>> cost(
        robots.size(),
        vector<long long>(shelterCount, infinity));

    for(size_t robotIndex = 0; robotIndex < robots.size(); ++robotIndex)
    {
        vector<int> distances = distancesToShelters(
            maze, robots[robotIndex], shelters);
        for (size_t shelterIndex = 0; shelterIndex < shelterCount; ++shelterIndex)
        {
            int distance = distances[shelterIndex];
            if (distance >= 0)
            {
                cost[robotIndex][shelterIndex] = distance;
            }
        }
    }

    if (robots.empty())
    {
        return 0;
    }

    size_t stateCount = 1ULL << shelterCount;
    vector<long long> dp(stateCount, infinity);
    dp[0] = 0;

    for(size_t state = 0; state < stateCount; ++state)
    {
        size_t robotIndex = 0;
        for(size_t shelter = 0; shelter < shelterCount; ++shelter)
        {
            if ((state & (1ULL << shelter)) != 0)
            {
                ++robotIndex;
            }
        }
        if(robotIndex >= robots.size())
        {
            continue;
        }

        for(size_t shelterIndex = 0; shelterIndex < shelterCount; ++shelterIndex)
        {
            size_t shelterBit = 1ULL << shelterIndex;
            if((state & shelterBit) == 0 && cost[robotIndex][shelterIndex] != infinity)
            {
                size_t nextState = state | shelterBit;
                dp[nextState] = min(
                    dp[nextState],
                    dp[state] + cost[robotIndex][shelterIndex]);
            }
        }
    }

    return dp[stateCount - 1] == infinity ? -1 : dp[stateCount - 1];
}

int main()
{
    ifstream input("input.txt");
    if(!input)
    {
        cerr << "Unable to open input.txt" << endl;
        return 1;
    }

    vector<string> maze;
    string line;
    long long product = 1;
    bool hasMaze = false;

    while(getline(input, line))
    {
        if(!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        if(line.empty())
        {
            if(hasMaze)
            {
                long long minimum = minimumMazeMoves(maze);
                if(minimum < 0)
                {
                    cerr << "Maze has no valid robot/shelter assignment" << endl;
                    return 1;
                }
                product *= minimum;
                maze.clear();
                hasMaze = false;
            }
        }
        else
        {
            maze.push_back(line);
            hasMaze = true;
        }
    }

    if(hasMaze)
    {
        long long minimum = minimumMazeMoves(maze);
        if(minimum < 0)
        {
            cerr << "Maze has no valid robot/shelter assignment" << endl;
            return 1;
        }
        product *= minimum;
    }

    cout << product << endl;
}