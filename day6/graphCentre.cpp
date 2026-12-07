#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>
#include <sstream>
#include <queue>
#include <climits>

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

    vector<int> corners;
    for(const auto &node : graph)
    {
        if(node.second.size() == 2)
        {
            corners.push_back(node.first);
        }
    }

    vector<unordered_map<int, int>> cornerDistances;
    for(int corner : corners)
    {
        cornerDistances.push_back(bfs(corner, graph));
    }

    int smallestMaxDistance = INT_MAX;
    int centreNodeID = 0;

    for(const auto &node : graph)
    {
        int maxDistance = 0;

        for(const auto &distances : cornerDistances)
        {
            int distance = distances.at(node.first);

            if(distance > maxDistance)
            {
                maxDistance = distance;
            }
        }

        if(maxDistance < smallestMaxDistance)
        {
            smallestMaxDistance = maxDistance;
            centreNodeID = node.first;
        }
    }

    cout << "Centre node ID: " << centreNodeID << endl;
}