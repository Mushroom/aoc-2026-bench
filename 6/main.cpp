#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <ranges>
#include <cstdint>
#include <map>
#include <set>
#include <sstream>
#include <queue>
#include <algorithm>

std::vector<int32_t> GetDistances(const std::map<int32_t, std::set<int32_t>>& connections, int32_t startNode, int32_t maxNode)
{
    std::vector<int32_t> distances(maxNode + 1, -1);

    std::queue<int32_t> queue;
    queue.push(startNode);

    distances[startNode] = 0;

    while (!queue.empty())
    {
        auto currentNode = queue.front();
        queue.pop();

        for (auto nextNode : connections.at(currentNode))
        {
            if (distances[nextNode] == -1)
            {
                distances[nextNode] = distances[currentNode] + 1;
                queue.push(nextNode);
            }
        }
    }

    return distances;
}

std::vector<std::pair<int32_t, int32_t>> GetPointsInManhattanRadius(std::pair<int32_t, int32_t> origin, int32_t radius)
{
    std::vector<std::pair<int32_t, int32_t>> coords;

    if(radius == 0)
    {
        coords.push_back(origin);
    }

    for(int32_t i = 0; i < radius; ++i)
    {
        coords.push_back({origin.first - radius + i, origin.second - i});
        coords.push_back({origin.first - i, origin.second + radius - i});
        coords.push_back({origin.first + radius - i, origin.second + i});
        coords.push_back({origin.first + i, origin.second - radius + i});
    }

    return coords;
}

int main(int argc, char* argv[])
{
#if !NDEBUG
    std::cout << "[DEBUG] Loading file from: " << argv[1] << std::endl;
#endif

    // Read input file
    std::ifstream inputFileStream(argv[1]);

    // Load input into map
    std::map<int32_t, std::set<int32_t>> nodeConnections;
    std::string inputLine;
    while(std::getline(inputFileStream, inputLine))
    {
        auto separator = inputLine.find('-');

        int32_t src = std::stoul(inputLine.substr(0, separator));

        std::istringstream destinations(inputLine.substr(separator + 1));

        std::string destination;

        while (std::getline(destinations, destination, ','))
        {
            int32_t dst = std::stoul(destination);

            nodeConnections[src].insert(dst);
            nodeConnections[dst].insert(src);
        }
    }
    
    // Find the corners
    std::vector<int32_t> cornerNodes;
    for(auto [node, connections] : nodeConnections)
    {
        if(connections.size() == 2)
        {
            cornerNodes.push_back(node);
        }
    }

    int32_t maxNode = nodeConnections.rbegin()->first;
    std::vector<std::vector<int32_t>> distances;
    for(auto corner : cornerNodes)
    {
        auto distance = GetDistances(nodeConnections, corner, maxNode);
        distances.push_back(distance);
    }

    int32_t p1Answer = 0;
    for(auto [node, _] : nodeConnections)
    {
        if(distances[0][node] == distances[1][node] &&
           distances[1][node] == distances[2][node] &&
           distances[2][node] == distances[3][node])
        {
            p1Answer = node;
            break;
        }
    }

    // Part 2
    std::map<int32_t, std::pair<int32_t, int32_t>> nodeMap;
    nodeMap.emplace(1, std::make_pair(47, 30));
    nodeMap.emplace(2, std::make_pair(29, 59));
    nodeMap.emplace(3, std::make_pair(56, 35));

    std::vector<std::vector<int32_t>> allDistances(maxNode + 1);
    
    for (const auto& [node, coords] : nodeMap)
    {
        allDistances[node] = GetDistances(nodeConnections, node, maxNode);
    }

    for(auto [node, _] : nodeConnections)
    {
        if(nodeMap.contains(node))
            continue;

        auto distance = allDistances[1][node];
        auto candidateCoords = GetPointsInManhattanRadius(nodeMap.at(1), distance);
        std::ranges::sort(candidateCoords);

        for(auto [x, y] : nodeMap)
        {
            distance = allDistances[x][node];
            auto manhattanPoints = GetPointsInManhattanRadius(y, distance);

            std::ranges::sort(manhattanPoints);

            std::vector<std::pair<int32_t, int32_t>> intersection;
            std::ranges::set_intersection(candidateCoords, manhattanPoints, std::back_inserter(intersection));

            candidateCoords = std::move(intersection);

            if(candidateCoords.size() == 1)
            {
                nodeMap[node] = candidateCoords[0];
                allDistances[node] = GetDistances(nodeConnections, node, maxNode);
                break;
            }
        }
    }

    std::cout << p1Answer << '\n';
    std::cout << nodeMap[2026].first << "," << nodeMap[2026].second << '\n';
}
