#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <sstream>
#include <queue>
#include <cmath>
#include <set>

using namespace std;

unordered_map<int, int> bfs(int startNode, const unordered_map<int, vector<int>>& graph)
{
    unordered_map<int, int> distances;
    queue<int> q;

    q.push(startNode);
    distances[startNode] = 0;

    while(!q.empty())
    {
        int current = q.front();
        q.pop();

        for(int neighbour : graph.at(current))
        {
            if(distances.find(neighbour) == distances.end())
            {
                distances[neighbour] = distances[current] + 1;
                q.push(neighbour);
            }
        }
    }

    return distances;
}

int main()
{
    ifstream input("input.txt");
    
    unordered_map<int, vector<int>> graph;

    // parse and convert to undirected adjacency list
    string line;
    while(getline(input, line))
    {
        size_t dashPosition = line.find('-');
        int nodeID = stoi(line.substr(0, dashPosition));
        string neighbours = line.substr(dashPosition + 1);

        stringstream ss(neighbours);
        string neighbourString;
        while (getline(ss, neighbourString, ','))
        {
            int neighbour = stoi(neighbourString);
            graph[nodeID].push_back(neighbour);
            graph[neighbour].push_back(nodeID); //makes undirected
        }
    }

    int side = sqrt(graph.size());

    vector<int> corners;
    for(const auto& node : graph)
    {
        if(node.second.size() == 2)
        {
            corners.push_back(node.first);
        }
    }

    const int knownX[] = {47, 29, 56};
    const int knownY[] = {30, 59, 35};
    const int knownIDs[] = {1, 2, 3};

    //store possible answers
    set<pair<int, int>> answers;

    //try every corner as the local origin
    for(int cornerA : corners)
    {
        auto distA = bfs(cornerA, graph);

        //try both adjacent corners as the local X axis
        for(int cornerB : corners)
        {
            if(cornerA == cornerB) continue;

            auto distB = bfs(cornerB, graph);

            //adjacent corners must be side - 1 steps apart
            if(distA.at(cornerB) != side - 1) continue;

            auto getLocalCoordinates = [&](int nodeID)
            {
                int dA = distA.at(nodeID);
                int dB = distB.at(nodeID);

                int x = (dA - dB + side - 1) / 2;
                int y = dA - x;

                return pair<int, int>{x, y};
            };

            auto local1 = getLocalCoordinates(1);
            auto local2 = getLocalCoordinates(2);
            auto local3 = getLocalCoordinates(3);
            auto local2026 = getLocalCoordinates(2026);

            //try swapping axes and reversing either axis
            for(int swapAxes = 0; swapAxes < 2; swapAxes++)
            {
                for(int sx : {-1, 1})
                {
                    for(int sy : {-1, 1})
                    {
                        auto transform = [&](pair<int, int> p)
                        {
                            int u = swapAxes ? p.second : p.first;
                            int v = swapAxes ? p.first : p.second;

                            int u1 = swapAxes ? local1.second : local1.first;
                            int v1 = swapAxes ? local1.first : local1.second;

                            int x = 47 + sx * (u - u1);
                            int y = 30 + sy * (v - v1);

                            return pair<int, int>{x, y};
                        };

                        //check whether this orientation matches all three known reference coordinates
                        bool valid = true;
                        for(int i = 0; i < 3; i++)
                        {
                            pair<int, int> local;

                            if(i == 0) local = local1;
                            if(i == 1) local = local2;
                            if(i == 2) local = local3;

                            auto actual = transform(local);

                            if(actual.first != knownX[i] ||
                               actual.second != knownY[i])
                            {
                                valid = false;
                                break;
                            }
                        }

                        if(valid)
                        {
                            answers.insert(transform(local2026));
                        }
                    }
                }
            }
        }
    }

    auto answer = *answers.begin();
    cout << "Node 2026 location: " << answer.first << "," << answer.second << endl;
}