#include <iostream>
#include <fstream>
#include <array>
#include <deque>
#include <stdexcept>
#include <vector>
#include <string>
#include <utility>

using namespace std;

vector<vector<char>> mainboard;

const int UP    = 1;
const int DOWN  = 2;
const int LEFT  = 4;
const int RIGHT = 8;

const array<int, 6> SHAPES = {
    UP | DOWN,
    LEFT | RIGHT,
    DOWN | RIGHT,
    DOWN | LEFT,
    UP | RIGHT,
    UP | LEFT
};

const array<char, 6> TILES = {'|', '-', 'F', '7', 'L', 'J'};
const array<int, 4> DIRECTIONS = {UP, DOWN, LEFT, RIGHT};
const array<int, 4> OPPOSITE = {DOWN, UP, RIGHT, LEFT};
const array<int, 4> DX = {0, 0, -1, 1};
const array<int, 4> DY = {-1, 1, 0, 0};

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

int getShapeIndex(char tile)
{
    for (int i = 0; i < (int)TILES.size(); i++)
    {
        if (TILES[i] == tile)
        {
            return i;
        }
    }

    return -1;
}

class CircuitSolver
{
public:
    explicit CircuitSolver(const vector<vector<char>>& board)
        : width((int)board[0].size()),
          height((int)board.size()),
          neighbours(width * height),
          domains(width * height, 0)
    {
        for (int y = 0; y < height; y++)
        {
            for (int x = 0; x < width; x++)
            {
                int cell = index(x, y);
                char tile = board[y][x];

                if (tile == '#')
                {
                    continue;
                }

                cellCount++;
                if (tile == '.')
                {
                    domains[cell] = (1u << SHAPES.size()) - 1;
                }
                else
                {
                    int shapeIndex = getShapeIndex(tile);
                    if (shapeIndex < 0)
                    {
                        throw runtime_error("Invalid tile on mainboard");
                    }

                    domains[cell] = 1u << shapeIndex;
                }

                for (int direction = 0; direction < 4; direction++)
                {
                    int nx = x + DX[direction];
                    int ny = y + DY[direction];
                    if (ny >= 0 && ny < height && nx >= 0 && nx < width &&
                    board[ny][nx] != '#')
                    {
                        neighbours[cell][direction] = index(nx, ny);
                    }
                    else
                    {
                        neighbours[cell][direction] = -1;
                    }
                }
            }
        }
    }

    bool solve()
    {
        vector<int> allCells;
        for (int cell = 0; cell < (int)domains.size(); cell++)
        {
            if (domains[cell] != 0)
            {
                allCells.push_back(cell);
            }
        }

        if (!propagate(domains, allCells))
        {
            return false;
        }

        return search(domains);
    }

    int getShapeAt(int x, int y) const
    {
        int domain = domains[index(x, y)];
        for (int i = 0; i < (int)SHAPES.size(); i++)
        {
            if (domain == (unsigned char)(1u << i))
            {
                return SHAPES[i];
            }
        }

        throw runtime_error("Circuit solution contains an unresolved tile");
    }

private:
    int width;
    int height;
    int cellCount = 0;
    vector<array<int, 4>> neighbours;
    vector<unsigned char> domains;

    int index(int x, int y) const
    {
        return y * width + x;
    }

    bool propagate(vector<unsigned char>& currentDomains,
    const vector<int>& seeds) const
    {
        deque<int> pending;
        vector<bool> queued(currentDomains.size(), false);

        for (int cell : seeds)
        {
            if (!queued[cell])
            {
                pending.push_back(cell);
                queued[cell] = true;
            }
        }

        while (!pending.empty())
        {
            int cell = pending.front();
            pending.pop_front();
            queued[cell] = false;

            unsigned char domain = currentDomains[cell];
            for (int direction = 0; direction < 4; direction++)
            {
                int neighbour = neighbours[cell][direction];
                unsigned char valid = 0;

                for (int shape = 0; shape < (int)SHAPES.size(); shape++)
                {
                    if (!(domain & (1u << shape)))
                    {
                        continue;
                    }

                    bool connects = SHAPES[shape] & DIRECTIONS[direction];
                    if (neighbour < 0)
                    {
                        if (!connects)
                        {
                            valid |= 1u << shape;
                        }
                        continue;
                    }

                    unsigned char neighbourDomain =
                    currentDomains[neighbour];
                    for (int neighbourShape = 0;
                    neighbourShape < (int)SHAPES.size();
                    neighbourShape++)
                    {
                        if (!(neighbourDomain & (1u << neighbourShape)))
                        {
                            continue;
                        }

                        bool neighbourConnects =
                        SHAPES[neighbourShape] & OPPOSITE[direction];
                        if (connects == neighbourConnects)
                        {
                            valid |= 1u << shape;
                            break;
                        }
                    }
                }

                if (valid == 0)
                {
                    return false;
                }

                if (valid != domain)
                {
                    currentDomains[cell] = valid;
                    domain = valid;

                    for (int neighbourDirection = 0;
                    neighbourDirection < 4;
                    neighbourDirection++)
                    {
                        int affected =
                        neighbours[cell][neighbourDirection];
                        if (affected >= 0 && !queued[affected])
                        {
                            pending.push_back(affected);
                            queued[affected] = true;
                        }
                    }
                }
            }
        }

        return true;
    }

    bool hasPrematureCycle(const vector<unsigned char>& currentDomains) const
    {
        vector<array<int, 4>> forcedEdges(currentDomains.size());
        vector<int> forcedDegree(currentDomains.size(), 0);
        vector<array<int, 4>> possibleEdges(currentDomains.size());
        vector<int> possibleDegree(currentDomains.size(), 0);

        for (int cell = 0; cell < (int)currentDomains.size(); cell++)
        {
            if (currentDomains[cell] == 0)
            {
                continue;
            }

            for (int direction = 0; direction < 4; direction++)
            {
                int neighbour = neighbours[cell][direction];
                if (neighbour < 0 || neighbour < cell)
                {
                    continue;
                }

                bool cellAlwaysConnects = true;
                bool neighbourAlwaysConnects = true;
                bool cellCanConnect = false;
                bool neighbourCanConnect = false;

                for (int shape = 0; shape < (int)SHAPES.size(); shape++)
                {
                    if (currentDomains[cell] & (1u << shape))
                    {
                        cellCanConnect |=
                        SHAPES[shape] & DIRECTIONS[direction];
                        cellAlwaysConnects &=
                        SHAPES[shape] & DIRECTIONS[direction];
                    }

                    if (currentDomains[neighbour] & (1u << shape))
                    {
                        neighbourCanConnect |=
                        SHAPES[shape] & OPPOSITE[direction];
                        neighbourAlwaysConnects &=
                        SHAPES[shape] & OPPOSITE[direction];
                    }
                }

                if (cellCanConnect && neighbourCanConnect)
                {
                    possibleEdges[cell][possibleDegree[cell]++] = neighbour;
                    possibleEdges[neighbour][possibleDegree[neighbour]++] =
                    cell;
                }

                if (cellAlwaysConnects && neighbourAlwaysConnects)
                {
                    forcedEdges[cell][forcedDegree[cell]++] = neighbour;
                    forcedEdges[neighbour][forcedDegree[neighbour]++] = cell;
                }
            }
        }

        int start = -1;
        for (int cell = 0; cell < (int)currentDomains.size(); cell++)
        {
            if (currentDomains[cell] != 0)
            {
                start = cell;
                break;
            }
        }

        if (start < 0)
        {
            return true;
        }

        vector<bool> reachable(currentDomains.size(), false);
        vector<int> pending = {start};
        reachable[start] = true;
        int reachableCount = 0;
        while (!pending.empty())
        {
            int cell = pending.back();
            pending.pop_back();
            reachableCount++;

            for (int edge = 0; edge < possibleDegree[cell]; edge++)
            {
                int neighbour = possibleEdges[cell][edge];
                if (!reachable[neighbour])
                {
                    reachable[neighbour] = true;
                    pending.push_back(neighbour);
                }
            }
        }

        if (reachableCount != cellCount)
        {
            return true;
        }

        vector<bool> visited(currentDomains.size(), false);
        for (int start = 0; start < (int)currentDomains.size(); start++)
        {
            if (currentDomains[start] == 0 || visited[start])
            {
                continue;
            }

            vector<int> component = {start};
            visited[start] = true;
            bool closed = true;

            for (size_t i = 0; i < component.size(); i++)
            {
                int cell = component[i];
                if (forcedDegree[cell] != 2)
                {
                    closed = false;
                }

                for (int edge = 0; edge < forcedDegree[cell]; edge++)
                {
                    int neighbour = forcedEdges[cell][edge];
                    if (!visited[neighbour])
                    {
                        visited[neighbour] = true;
                        component.push_back(neighbour);
                    }
                }
            }

            if (closed && (int)component.size() != cellCount)
            {
                return true;
            }
        }

        return false;
    }

    bool isCompleteCircuit(const vector<unsigned char>& currentDomains) const
    {
        int start = -1;
        for (int cell = 0; cell < (int)currentDomains.size(); cell++)
        {
            if (currentDomains[cell] != 0)
            {
                start = cell;
                break;
            }
        }

        if (start < 0)
        {
            return false;
        }

        vector<bool> visited(currentDomains.size(), false);
        vector<int> pending = {start};
        visited[start] = true;
        int visitedCount = 0;

        while (!pending.empty())
        {
            int cell = pending.back();
            pending.pop_back();
            visitedCount++;

            int shapeIndex = 0;
            while (!(currentDomains[cell] & (1u << shapeIndex)))
            shapeIndex++;

            for (int direction = 0; direction < 4; direction++)
            {
                if (!(SHAPES[shapeIndex] & DIRECTIONS[direction]))
                {
                    continue;
                }

                int neighbour = neighbours[cell][direction];
                if (neighbour < 0)
                {
                    return false;
                }

                if (!visited[neighbour])
                {
                    visited[neighbour] = true;
                    pending.push_back(neighbour);
                }
            }
        }

        return visitedCount == cellCount;
    }

    bool search(vector<unsigned char>& currentDomains)
    {
        if (hasPrematureCycle(currentDomains))
        {
            return false;
        }

        int choice = -1;
        int smallestDomain = (int)SHAPES.size() + 1;
        int mostUnresolvedNeighbours = -1;

        for (int cell = 0; cell < (int)currentDomains.size(); cell++)
        {
            int domainSize = __builtin_popcount(currentDomains[cell]);
            if (domainSize <= 1 || domainSize > smallestDomain)
            {
                continue;
            }

            int unresolvedNeighbours = 0;
            for (int neighbour : neighbours[cell])
            {
                if (neighbour >= 0 &&
                __builtin_popcount(currentDomains[neighbour]) > 1)
                {
                    unresolvedNeighbours++;
                }
            }

            if (domainSize < smallestDomain ||
            unresolvedNeighbours > mostUnresolvedNeighbours)
            {
                choice = cell;
                smallestDomain = domainSize;
                mostUnresolvedNeighbours = unresolvedNeighbours;
            }
        }

        if (choice < 0)
        {
            return isCompleteCircuit(currentDomains);
        }

        for (int shape = 0; shape < (int)SHAPES.size(); shape++)
        {
            unsigned char candidate = 1u << shape;
            if (!(currentDomains[choice] & candidate))
            {
                continue;
            }

            vector<unsigned char> nextDomains = currentDomains;
            nextDomains[choice] = candidate;

            vector<int> affected = {choice};
            for (int neighbour : neighbours[choice])
            {
                if (neighbour >= 0)
                {
                    affected.push_back(neighbour);
                }
            }

            if (propagate(nextDomains, affected) && search(nextDomains))
            {
                currentDomains = move(nextDomains);
                return true;
            }
        }

        return false;
    }
};

long long deduceCompleteCircuit()
{
    if (mainboard.empty() || mainboard[0].empty())
    {
        throw runtime_error("Mainboard is empty");
    }

    for (const vector<char>& row : mainboard)
    {
        if (row.size() != mainboard[0].size())
        {
            throw runtime_error("Mainboard rows have different widths");
        }
    }

    CircuitSolver solver(mainboard);
    if (!solver.solve())
    {
        throw runtime_error("Could not complete a single connected circuit");
    }

    long long totalTime = 0;
    for (int y = 0; y < (int)mainboard.size(); y++)
    {
        for (int x = 0; x < (int)mainboard[y].size(); x++)
        {
            if (mainboard[y][x] == '#')
            {
                continue;
            }

            int shape = solver.getShapeAt(x, y);
            for (int i = 0; i < (int)SHAPES.size(); i++)
            {
                if (SHAPES[i] == shape)
                {
                    mainboard[y][x] = TILES[i];
                }
            }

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

    cout << deduceCompleteCircuit() << endl;
}