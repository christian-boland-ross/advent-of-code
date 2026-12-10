#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <functional>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

using State = vector<uint16_t>;

static string encodeState(const State& state)
{
    string encoded;
    encoded.reserve(state.size() * 2);
    for (uint16_t position : state)
    {
        encoded.push_back(static_cast<char>(position & 0xff));
        encoded.push_back(static_cast<char>(position >> 8));
    }
    return encoded;
}

static State decodeState(const string& encoded)
{
    State state;
    state.reserve(encoded.size() / 2);
    for (size_t i = 0; i < encoded.size(); i += 2)
    {
        uint16_t low = static_cast<unsigned char>(encoded[i]);
        uint16_t high = static_cast<unsigned char>(encoded[i + 1]);
        state.push_back(static_cast<uint16_t>(low | (high << 8)));
    }
    return state;
}

struct SearchNode
{
    int estimate;
    int distance;
    string state;
};

struct SearchNodeGreater
{
    bool operator()(const SearchNode& left, const SearchNode& right) const
    {
        if (left.estimate != right.estimate)
        {
            return left.estimate > right.estimate;
        }
        return left.distance < right.distance;
    }
};

static long long minimumBroadcastInstructions(const vector<string>& maze)
{
    vector<vector<int>> cellId(maze.size());
    vector<int> rowOfCell;
    vector<int> colOfCell;
    State initial;
    State goal;

    for (size_t row = 0; row < maze.size(); ++row)
    {
        cellId[row].assign(maze[row].size(), -1);
        for (size_t col = 0; col < maze[row].size(); ++col)
        {
            if (maze[row][col] == '#')
            {
                continue;
            }
            if (rowOfCell.size() >= UINT16_MAX)
            {
                cerr << "Maze has too many traversable cells" << endl;
                return -1;
            }

            int id = static_cast<int>(rowOfCell.size());
            cellId[row][col] = id;
            rowOfCell.push_back(static_cast<int>(row));
            colOfCell.push_back(static_cast<int>(col));
            if (maze[row][col] == '@')
            {
                initial.push_back(static_cast<uint16_t>(id));
            }
            else if (maze[row][col] == 'S')
            {
                goal.push_back(static_cast<uint16_t>(id));
            }
        }
    }

    if (initial.size() != goal.size())
    {
        return -1;
    }
    if (initial.empty())
    {
        return 0;
    }

    sort(initial.begin(), initial.end());
    sort(goal.begin(), goal.end());

    const int rowDelta[] = {0, 0, -1, 1};
    const int colDelta[] = {-1, 1, 0, 0};
    vector<array<uint16_t, 4>> nextCell(rowOfCell.size());
    for (size_t cell = 0; cell < rowOfCell.size(); ++cell)
    {
        for (int direction = 0; direction < 4; ++direction)
        {
            int nextRow = rowOfCell[cell] + rowDelta[direction];
            int nextCol = colOfCell[cell] + colDelta[direction];
            if (nextRow >= 0 && nextRow < static_cast<int>(maze.size()) &&
                nextCol >= 0 && nextCol < static_cast<int>(maze[nextRow].size()) &&
                cellId[nextRow][nextCol] >= 0)
            {
                nextCell[cell][direction] =
                    static_cast<uint16_t>(cellId[nextRow][nextCol]);
            }
            else
            {
                nextCell[cell][direction] = static_cast<uint16_t>(cell);
            }
        }
    }

    vector<vector<int>> distanceToShelter(
        goal.size(),
        vector<int>(rowOfCell.size(), -1));
    for (size_t shelter = 0; shelter < goal.size(); ++shelter)
    {
        queue<uint16_t> cells;
        distanceToShelter[shelter][goal[shelter]] = 0;
        cells.push(goal[shelter]);
        while (!cells.empty())
        {
            uint16_t cell = cells.front();
            cells.pop();
            for (int direction = 0; direction < 4; ++direction)
            {
                uint16_t neighbor = nextCell[cell][direction];
                if (neighbor != cell &&
                    distanceToShelter[shelter][neighbor] == -1)
                {
                    distanceToShelter[shelter][neighbor] =
                        distanceToShelter[shelter][cell] + 1;
                    cells.push(neighbor);
                }
            }
        }
    }

    const int unreachable = 100000000;
    auto estimateRemaining = [&](const State& state)
    {
        const int robotCount = static_cast<int>(state.size());
        vector<int> rowPotential(robotCount + 1, 0);
        vector<int> columnPotential(robotCount + 1, 0);
        vector<int> matchedRow(robotCount + 1, 0);
        vector<int> previousColumn(robotCount + 1, 0);
        int furthestNearestShelter = 0;

        for (uint16_t position : state)
        {
            int nearest = unreachable;
            for (size_t shelter = 0; shelter < goal.size(); ++shelter)
            {
                int distance = distanceToShelter[shelter][position];
                if (distance >= 0)
                {
                    nearest = min(nearest, distance);
                }
            }
            if (nearest == unreachable)
            {
                return unreachable;
            }
            furthestNearestShelter = max(furthestNearestShelter, nearest);
        }

        for (int row = 1; row <= robotCount; ++row)
        {
            matchedRow[0] = row;
            int currentColumn = 0;
            vector<int> minimumReducedCost(robotCount + 1, unreachable);
            vector<bool> used(robotCount + 1, false);
            do
            {
                used[currentColumn] = true;
                int currentRow = matchedRow[currentColumn];
                int delta = unreachable;
                int nextColumn = 0;
                for (int column = 1; column <= robotCount; ++column)
                {
                    if (used[column])
                    {
                        continue;
                    }

                    int edgeCost = distanceToShelter[column - 1][state[currentRow - 1]];
                    if (edgeCost < 0)
                    {
                        edgeCost = unreachable;
                    }
                    int reducedCost = edgeCost -
                        rowPotential[currentRow] - columnPotential[column];
                    if (reducedCost < minimumReducedCost[column])
                    {
                        minimumReducedCost[column] = reducedCost;
                        previousColumn[column] = currentColumn;
                    }
                    if (minimumReducedCost[column] < delta)
                    {
                        delta = minimumReducedCost[column];
                        nextColumn = column;
                    }
                }

                if (delta >= unreachable)
                {
                    return unreachable;
                }
                for (int column = 0; column <= robotCount; ++column)
                {
                    if (used[column])
                    {
                        rowPotential[matchedRow[column]] += delta;
                        columnPotential[column] -= delta;
                    }
                    else
                    {
                        minimumReducedCost[column] -= delta;
                    }
                }
                currentColumn = nextColumn;
            } while (matchedRow[currentColumn] != 0);

            do
            {
                int nextColumn = previousColumn[currentColumn];
                matchedRow[currentColumn] = matchedRow[nextColumn];
                currentColumn = nextColumn;
            } while (currentColumn != 0);
        }

        int minimumTotalDistance = -columnPotential[0];
        if (minimumTotalDistance >= unreachable)
        {
            return unreachable;
        }
        int averageDistance =
            (minimumTotalDistance + robotCount - 1) / robotCount;
        return max(furthestNearestShelter, averageDistance);
    };

    string goalKey = encodeState(goal);
    string initialKey = encodeState(initial);
    unordered_map<string, int> bestDistance;
    priority_queue<SearchNode, vector<SearchNode>, SearchNodeGreater> pending;
    int initialEstimate = estimateRemaining(initial);
    if (initialEstimate >= unreachable)
    {
        return -1;
    }
    bestDistance.emplace(initialKey, 0);
    pending.push({initialEstimate, 0, initialKey});

    while (!pending.empty())
    {
        SearchNode currentNode = pending.top();
        pending.pop();
        const string& currentKey = currentNode.state;
        int currentDistance = currentNode.distance;
        auto knownDistance = bestDistance.find(currentKey);
        if (knownDistance == bestDistance.end() ||
            knownDistance->second != currentDistance)
        {
            continue;
        }
        if (currentKey == goalKey)
        {
            return currentDistance;
        }

        State current = decodeState(currentKey);
        for (int direction = 0; direction < 4; ++direction)
        {
            State next;
            next.reserve(current.size());
            for (uint16_t position : current)
            {
                next.push_back(nextCell[position][direction]);
            }
            sort(next.begin(), next.end());

            string nextKey = encodeState(next);
            int nextDistance = currentDistance + 1;
            auto knownNext = bestDistance.find(nextKey);
            if (knownNext == bestDistance.end() ||
                nextDistance < knownNext->second)
            {
                int estimate = estimateRemaining(next);
                if (estimate < unreachable)
                {
                    bestDistance[nextKey] = nextDistance;
                    pending.push(
                        {nextDistance + estimate, nextDistance, move(nextKey)});
                }
            }
        }
    }

    return -1;
}

int main(int argc, char* argv[])
{
    const char* inputPath = argc > 1 ? argv[1] : "input.txt";
    ifstream input(inputPath);
    if (!input)
    {
        cerr << "Unable to open " << inputPath << endl;
        return 1;
    }

    vector<string> maze;
    string line;
    long long product = 1;
    bool hasMaze = false;

    while (getline(input, line))
    {
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        if (line.empty())
        {
            if (hasMaze)
            {
                long long minimum = minimumBroadcastInstructions(maze);
                if (minimum < 0)
                {
                    cerr << "Maze has no valid broadcast solution" << endl;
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

    if (hasMaze)
    {
        long long minimum = minimumBroadcastInstructions(maze);
        if (minimum < 0)
        {
            cerr << "Maze has no valid broadcast solution" << endl;
            return 1;
        }
        product *= minimum;
    }

    cout << product << endl;
    return 0;
}
