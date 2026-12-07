#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <ranges>
#include <cstdint>
#include <map>
#include <sstream>
#include <queue>
#include <algorithm>
#include <limits>

std::vector<int32_t> GetDistances(const std::vector<std::vector<int32_t>>& connections, int32_t startNode, int32_t maxNode)
{
    std::vector<int32_t> distances(maxNode + 1, -1);

    std::queue<int32_t> queue;
    queue.push(startNode);

    distances[startNode] = 0;

    while (!queue.empty())
    {
        auto currentNode = queue.front();
        queue.pop();

        for (auto nextNode : connections[currentNode])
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

std::pair<int32_t, int32_t> GetGridCoord(int32_t distA, int32_t distB, int32_t sideLength) noexcept
{
    const int32_t gx = (distA - distB + sideLength) / 2;
    const int32_t gy = (distA + distB - sideLength) / 2;
    return {gx, gy};
}

std::pair<int32_t, int32_t> MapToGlobal(std::pair<int32_t, int32_t> localPosition, std::pair<int32_t, int32_t> knownLocal, std::pair<int32_t, int32_t> knownGlobal, std::pair<int32_t, int32_t> axisX, std::pair<int32_t, int32_t> axisY)
{
    const int32_t dx = localPosition.first - knownLocal.first;
    const int32_t dy = localPosition.second - knownLocal.second;

    return {
        knownGlobal.first + dx * axisX.first + dy * axisY.first,
        knownGlobal.second + dx * axisX.second + dy * axisY.second
    };
}

int main(int argc, char* argv[])
{
#if !NDEBUG
    std::cout << "[DEBUG] Loading file from: " << argv[1] << std::endl;
#endif

    // Read input file
    std::ifstream inputFileStream(argv[1]);

    std::vector<std::pair<int32_t, int32_t>> edges;
    int32_t maxNode = 0;
    std::string inputLine;
    while(std::getline(inputFileStream, inputLine))
    {
        auto separator = inputLine.find('-');

        int32_t src = std::stoul(inputLine.substr(0, separator));
        maxNode = std::max(maxNode, src);

        std::istringstream destinations(inputLine.substr(separator + 1));

        std::string destination;

        while (std::getline(destinations, destination, ','))
        {
            int32_t dst = std::stoul(destination);
            maxNode = std::max(maxNode, dst);
            edges.emplace_back(src, dst);
        }
    }

    std::vector<std::vector<int32_t>> nodeConnections(maxNode + 1);
    std::vector<uint8_t> activeNode(maxNode + 1, 0);
    for (auto [src, dst] : edges)
    {
        activeNode[src] = 1;
        activeNode[dst] = 1;
        nodeConnections[src].push_back(dst);
        nodeConnections[dst].push_back(src);
    }

    for(auto& adjacentNodes : nodeConnections)
    {
        std::ranges::sort(adjacentNodes);
        auto [first, last] = std::ranges::unique(adjacentNodes);
        adjacentNodes.erase(first, last);
    }

    // Find the corners
    std::vector<int32_t> cornerNodes;
    for(int32_t node = 0; node <= maxNode; ++node)
    {
        if(activeNode[node] && nodeConnections[node].size() == 2)
        {
            cornerNodes.push_back(node);
        }
    }

    const int32_t firstCorner = cornerNodes[0];
    const auto distFromFirst = GetDistances(nodeConnections, firstCorner, maxNode);

    int32_t adjacentCorner = -1;
    int32_t sideLength = std::numeric_limits<int32_t>::max();
    for(size_t i = 1; i < cornerNodes.size(); ++i)
    {
        const int32_t candidate = cornerNodes[i];
        const int32_t d = distFromFirst[candidate];
        if(d > 0 && d < sideLength)
        {
            sideLength = d;
            adjacentCorner = candidate;
        }
    }

    const auto distFromAdjacent = GetDistances(nodeConnections, adjacentCorner, maxNode);

    std::vector<std::pair<int32_t, int32_t>> gridCoords(maxNode + 1, {0, 0});
    for(int32_t node = 0; node <= maxNode; ++node)
    {
        if(!activeNode[node]) continue;
        gridCoords[node] = GetGridCoord(distFromFirst[node], distFromAdjacent[node], sideLength);
    }

    const std::pair<int32_t, int32_t> centerCoord = {sideLength / 2, sideLength / 2};
    int32_t p1Answer = 0;
    for(int32_t node = 0; node <= maxNode; ++node)
    {
        if(!activeNode[node]) continue;
        if(gridCoords[node] == centerCoord)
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

    std::vector<std::pair<int32_t, int32_t>> unitDirs = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    const std::pair<int32_t, int32_t> knownLocal = gridCoords[1];
    const std::pair<int32_t, int32_t> knownGlobal = nodeMap.at(1);

    std::pair<int32_t, int32_t> bestAxisX = {1, 0};
    std::pair<int32_t, int32_t> bestAxisY = {0, 1};

    for(auto axisX : unitDirs)
    {
        bool found = false;
        for(auto axisY : unitDirs)
        {
            bool allMatch = true;
            for(const auto& [knownNode, knownCoord] : nodeMap)
            {
                if(MapToGlobal(gridCoords[knownNode], knownLocal, knownGlobal, axisX, axisY) != knownCoord)
                {
                    allMatch = false;
                    break;
                }
            }

            if(allMatch)
            {
                bestAxisX = axisX;
                bestAxisY = axisY;
                found = true;
                break;
            }
        }
        if(found) break;
    }

    for(int32_t node = 0; node <= maxNode; ++node)
    {
        if(!activeNode[node] || nodeMap.contains(node))
            continue;

        nodeMap[node] = MapToGlobal(gridCoords[node], knownLocal, knownGlobal, bestAxisX, bestAxisY);
    }

    std::cout << p1Answer << '\n';
    std::cout << nodeMap[2026].first << "," << nodeMap[2026].second << '\n';
}
