#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <ranges>
#include <cstdint>
#include <cmath>
#include <map>

struct Location
{
    enum ResolveState
    {
        Unresolved,
        Resolved
    };

    enum LocationType
    {
        Absolute,
        Offset,
        Midpoint
    };

    std::string Name;
    LocationType Type;
    ResolveState State;
    int LocationX = 0;
    int LocationY = 0;
    int OffsetX = 0;
    int OffsetY = 0;
    std::string ExternalLocation1;
    std::string ExternalLocation2;
};

static std::map<std::string, int> SolveAxis(
    const std::vector<Location>& rules,
    const std::map<std::string, int>& locationIndexes,
    bool solveHorizontalCoordinate)
{
    int variableCount = static_cast<int>(locationIndexes.size());
    int equationCount = static_cast<int>(rules.size());
    std::vector<std::vector<double>> augmentedMatrix(
        equationCount, std::vector<double>(variableCount + 1, 0.0));

    for(int equationIndex = 0; equationIndex < equationCount; ++equationIndex)
    {
        const Location& rule = rules[equationIndex];
        int locationColumn = locationIndexes.at(rule.Name);

        if(rule.Type == Location::Absolute)
        {
            augmentedMatrix[equationIndex][locationColumn] = 1.0;
            augmentedMatrix[equationIndex][variableCount] =
                solveHorizontalCoordinate ? rule.LocationX : rule.LocationY;
        }
        else if(rule.Type == Location::Offset)
        {
            int externalLocationColumn = locationIndexes.at(rule.ExternalLocation1);
            augmentedMatrix[equationIndex][locationColumn] += 1.0;
            augmentedMatrix[equationIndex][externalLocationColumn] -= 1.0;
            augmentedMatrix[equationIndex][variableCount] =
                solveHorizontalCoordinate ? rule.OffsetX : rule.OffsetY;
        }
        else if(rule.Type == Location::Midpoint)
        {
            int firstExternalLocationColumn = locationIndexes.at(rule.ExternalLocation1);
            int secondExternalLocationColumn = locationIndexes.at(rule.ExternalLocation2);
            augmentedMatrix[equationIndex][locationColumn] += 2.0;
            augmentedMatrix[equationIndex][firstExternalLocationColumn] -= 1.0;
            augmentedMatrix[equationIndex][secondExternalLocationColumn] -= 1.0;
        }
    }

    constexpr double epsilon = 1e-9;
    int pivotRow = 0;
    std::vector<int> pivotColumns(equationCount, -1);

    for(int columnIndex = 0; columnIndex < variableCount && pivotRow < equationCount; ++columnIndex)
    {
        int pivotCandidateRow = pivotRow;
        for(int equationIndex = pivotRow + 1; equationIndex < equationCount; ++equationIndex)
        {
            if(std::fabs(augmentedMatrix[equationIndex][columnIndex])
                > std::fabs(augmentedMatrix[pivotCandidateRow][columnIndex]))
            {
                pivotCandidateRow = equationIndex;
            }
        }
        if(std::fabs(augmentedMatrix[pivotCandidateRow][columnIndex]) <= epsilon)
        {
            continue;
        }

        std::swap(augmentedMatrix[pivotRow], augmentedMatrix[pivotCandidateRow]);
        double pivotValue = augmentedMatrix[pivotRow][columnIndex];
        for(int columnToNormalize = columnIndex; columnToNormalize <= variableCount; ++columnToNormalize)
        {
            augmentedMatrix[pivotRow][columnToNormalize] /= pivotValue;
        }

        for(int equationIndex = 0; equationIndex < equationCount; ++equationIndex)
        {
            if(equationIndex != pivotRow
                && std::fabs(augmentedMatrix[equationIndex][columnIndex]) > epsilon)
            {
                double eliminationFactor = augmentedMatrix[equationIndex][columnIndex];
                for(int columnToEliminate = columnIndex; columnToEliminate <= variableCount; ++columnToEliminate)
                {
                    augmentedMatrix[equationIndex][columnToEliminate]
                        -= eliminationFactor * augmentedMatrix[pivotRow][columnToEliminate];
                }
            }
        }

        pivotColumns[pivotRow++] = columnIndex;
    }

    std::vector<std::string> locationNameByIndex(variableCount);
    for(const auto& [name, locationIndex] : locationIndexes)
    {
        locationNameByIndex[locationIndex] = name;
    }

    std::map<std::string, int> solvedLocations;
    for(int equationIndex = 0; equationIndex < pivotRow; ++equationIndex)
    {
        int nonzeroCoefficientCount = 0;
        for(int columnIndex = 0; columnIndex < variableCount; ++columnIndex)
        {
            if(std::fabs(augmentedMatrix[equationIndex][columnIndex]) > epsilon)
            {
                ++nonzeroCoefficientCount;
            }
        }
        if(nonzeroCoefficientCount == 1 && pivotColumns[equationIndex] >= 0)
        {
            solvedLocations[locationNameByIndex[pivotColumns[equationIndex]]]
                = static_cast<int>(std::llround(augmentedMatrix[equationIndex][variableCount]));
        }
    }
    return solvedLocations;
}

int main(int argc, char* argv[])
{
#if !NDEBUG
    std::cout << "[DEBUG] Loading file from: " << argv[1] << std::endl;
#endif

    std::ifstream inputFileStream(argv[1]);
    std::map<std::string, Location> locations;
    std::vector<Location> rules;
    std::map<std::string, int> locationIndexes;

    auto addIndex = [&](const std::string& name) {
        locationIndexes.try_emplace(name, static_cast<int>(locationIndexes.size()));
    };

    std::string inputLine;
    while(std::getline(inputFileStream, inputLine))
    {
        if(!inputLine.empty() && inputLine.back() == '\r')
        {
            inputLine.pop_back();
        }
        if(inputLine.empty())
        {
            continue;
        }

        std::vector<std::string> words =
            std::views::split(inputLine, ' ') | std::ranges::to<std::vector<std::string>>();
        addIndex(words[0]);

        switch(words[2][0])
        {
            case 'a':
                {
                    std::vector<int32_t> coords = std::views::split(words[3], ',') | std::views::transform([](auto&& part) { return std::stoi(std::string(part.begin(), part.end())); }) | std::ranges::to<std::vector>();
                    Location loc {.Name = words[0], .Type = Location::Absolute, .State = Location::Resolved, .LocationX = coords[0], .LocationY = coords[1]};
                    locations.emplace(words[0], loc);
                    rules.push_back(loc);
                    break;
                }
            case 'b':
                {
                    addIndex(words[3]);
                    addIndex(words[5]);
                    Location loc {.Name = words[0], .Type = Location::Midpoint, .State = Location::Unresolved, .ExternalLocation1 = words[3], .ExternalLocation2 = words[5]};
                    locations.emplace(words[0], loc);
                    rules.push_back(loc);
                    break;
                }
            default:
                {
                    addIndex(words[4]);
                    std::vector<int32_t> coords = std::views::split(words[2], ',') | std::views::transform([](auto&& part) { return std::stoi(std::string(part.begin(), part.end())); }) | std::ranges::to<std::vector>();
                    Location loc {.Name = words[0], .Type = Location::Offset, .State = Location::Unresolved, .OffsetX = coords[0], .OffsetY = coords[1], .ExternalLocation1 = words[4]};
                    locations.emplace(words[0], loc);
                    rules.push_back(loc);
                    break;
                }
        }
    }

    auto solvedX = SolveAxis(rules, locationIndexes, true);
    auto solvedY = SolveAxis(rules, locationIndexes, false);

    for(const auto& [name, _] : locationIndexes)
    {
        if(solvedX.contains(name) && solvedY.contains(name))
        {
            locations[name].LocationX = solvedX[name];
            locations[name].LocationY = solvedY[name];
            locations[name].State = Location::Resolved;
        }
    }

    std::cout << locations["SHOVEL"].LocationX << "," << locations["SHOVEL"].LocationY << '\n';
    std::cout << locations["X"].LocationX << "," << locations["X"].LocationY << '\n';
}
