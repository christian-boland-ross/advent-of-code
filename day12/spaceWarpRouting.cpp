#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

using namespace std;

const int ROOM_SIZE = 19;
using Room = array<array<char, ROOM_SIZE>, ROOM_SIZE>;

struct RoomDefinition
{
    Room recursive;
    Room mundane;
};

unordered_map<char, RoomDefinition> rooms;
unordered_map<string, int64_t> distances;

struct State
{
    int64_t distance;
    int x;
    int y;
    char entrySide;
};

struct StateGreater
{
    bool operator()(const State& left, const State& right) const
    {
        return left.distance > right.distance;
    }
};

unordered_map<string, int64_t> buildConnectivity(int level)
{
    unordered_map<string, int64_t> nextDistances;

    for (const auto& roomEntry : rooms)
    {
        char roomName = roomEntry.first;
        const Room& grid = level == 0
            ? roomEntry.second.mundane
            : roomEntry.second.recursive;

        const char startSides[] = {'t', 'b', 'l', 'r'};
        for (char startSide : startSides)
        {
            int startX;
            int startY;

            if (startSide == 't')
            {
                startX = ROOM_SIZE / 2;
                startY = 0;
            }
            else if (startSide == 'b')
            {
                startX = ROOM_SIZE / 2;
                startY = ROOM_SIZE - 1;
            }
            else if (startSide == 'l')
            {
                startX = 0;
                startY = ROOM_SIZE / 2;
            }
            else
            {
                startX = ROOM_SIZE - 1;
                startY = ROOM_SIZE / 2;
            }

            priority_queue<State, vector<State>, StateGreater> queue;
            unordered_map<string, int64_t> visited;

            queue.push({0, startX, startY, startSide});

            while (!queue.empty())
            {
                State state = queue.top();
                queue.pop();

                string stateKey = string({
                    static_cast<char>(state.x + 128),
                    static_cast<char>(state.y + 128),
                    state.entrySide
                });
                auto visitedIt = visited.find(stateKey);
                if (visitedIt != visited.end() && visitedIt->second < state.distance)
                    continue;

                const int dx[] = {-1, 1, 0, 0};
                const int dy[] = {0, 0, -1, 1};
                const char exitSides[] = {'l', 'r', 't', 'b'};
                const char nextEntrySides[] = {'r', 'l', 'b', 't'};

                for (int direction = 0; direction < 4; direction++)
                {
                    int nx = state.x + dx[direction];
                    int ny = state.y + dy[direction];
                    char exitSide = exitSides[direction];
                    char nextEntrySide = nextEntrySides[direction];
                    int64_t nextDistance = -1;

                    if (level == 0)
                    {
                        if (0 <= state.x && state.x < ROOM_SIZE &&
                            0 <= state.y && state.y < ROOM_SIZE &&
                            grid[state.y][state.x] == '.')
                        {
                            nextDistance = state.distance + 1;
                        }
                    }
                    else
                    {
                        if (0 <= state.x && state.x < ROOM_SIZE &&
                            0 <= state.y && state.y < ROOM_SIZE)
                        {
                            char childName = grid[state.y][state.x];
                            string childKey = string({
                                childName,
                                state.entrySide,
                                exitSide
                            });
                            auto childIt = distances.find(childKey);
                            if (childIt != distances.end())
                                nextDistance = state.distance + 1 + childIt->second;
                        }
                    }

                    if (nextDistance < 0)
                        continue;

                    if (0 <= nx && nx < ROOM_SIZE &&
                        0 <= ny && ny < ROOM_SIZE)
                    {
                        if (level == 0 && grid[ny][nx] == '#')
                            continue;

                        State next = {
                            nextDistance,
                            nx,
                            ny,
                            nextEntrySide
                        };

                        string nextKey = string({
                            static_cast<char>(nx + 128),
                            static_cast<char>(ny + 128),
                            nextEntrySide
                        });
                        auto nextIt = visited.find(nextKey);
                        if (nextIt == visited.end() || nextIt->second > nextDistance)
                        {
                            visited[nextKey] = nextDistance;
                            queue.push(next);
                        }
                    }
                    else
                    {
                        State next = {
                            nextDistance,
                            nx,
                            ny,
                            nextEntrySide
                        };

                        string terminalKey = string({
                            static_cast<char>(nx + 128),
                            static_cast<char>(ny + 128),
                            nextEntrySide
                        });
                        auto terminalIt = visited.find(terminalKey);
                        if (terminalIt == visited.end() || terminalIt->second > nextDistance)
                        {
                            visited[terminalKey] = nextDistance;
                            queue.push(next);
                        }
                    }
                }
            }

            int center = ROOM_SIZE / 2;
            auto finish = [&](int x, int y, char terminalEntry, char endSide)
            {
                string terminalKey = string({
                    static_cast<char>(x + 128),
                    static_cast<char>(y + 128),
                    terminalEntry
                });
                auto it = visited.find(terminalKey);
                if (it != visited.end())
                {
                    int64_t result = it->second - 1;
                    nextDistances[string({roomName, startSide, endSide})] = result;
                }
            };

            finish(center, -1, 'b', 't');
            finish(center, ROOM_SIZE, 't', 'b');
            finish(-1, center, 'r', 'l');
            finish(ROOM_SIZE, center, 'l', 'r');
        }
    }

    return nextDistances;
}

int main()
{
    ifstream input("input.txt");
    if (!input)
        input.open("day12/input.txt");

    if (!input)
    {
        cerr << "Unable to open input.txt" << endl;
        return 1;
    }

    string line;
    while (getline(input, line))
    {
        if (line.empty())
            continue;

        if (line.size() < 8 || line.substr(0, 5) != "Room ")
            continue;

        char roomName = line[6];
        RoomDefinition definition{};

        getline(input, line);
        for (int y = 0; y < ROOM_SIZE; y++)
        {
            getline(input, line);
            for (int x = 0; x < ROOM_SIZE; x++)
                definition.recursive[y][x] = line[x];
        }

        getline(input, line);
        for (int y = 0; y < ROOM_SIZE; y++)
        {
            getline(input, line);
            for (int x = 0; x < ROOM_SIZE; x++)
                definition.mundane[y][x] = line[x];
        }

        rooms[roomName] = definition;
    }

    for (int level = 0; level < 10; level++)
    {
        distances = buildConnectivity(level);
    }

    string resultKey = "Tlr";
    auto result = distances.find(resultKey);
    if (result == distances.end())
    {
        cerr << "No Tlr connectivity" << endl;
        return 1;
    }
    cout << result->second << '\n';
    return 0;
}
