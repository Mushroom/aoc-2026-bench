#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <map>
#include <cstdint>
#include <algorithm>

int main(int argc, char* argv[])
{
#if !NDEBUG
    std::cout << "[DEBUG] Loading file from: " << argv[1] << std::endl;
#endif

    // Read input file
    std::ifstream inputFileStream(argv[1]);

    // Load input into a map to count occurrences of each number
    std::map<std::uint64_t, std::uint64_t> inputMap;
    std::string inputLine;
    while(std::getline(inputFileStream, inputLine))
    {
        uint64_t parsedInt = std::stoul(inputLine);

        if(inputMap.contains(parsedInt))
        {
            inputMap[parsedInt]++;
        }
        else
        {
            inputMap[parsedInt] = 1;
        }
    }

    // Find the 3 most frequent numbers in the map
    std::vector<std::pair<std::uint64_t, std::uint64_t>> topThree;

    // Find the 3 least frequent numbers in the map
    std::vector<std::pair<std::uint64_t, std::uint64_t>> bottomThree;

    for(const auto& [key, value] : inputMap)
    {
        // Part 1: Find the 3 most frequent numbers
        // Fill up the array first
        if(topThree.size() < 3)
        {
            topThree.push_back({key, value});
        }
        else
        {
            // Find the smallest element in topThree
            auto smallestElement = std::min_element(topThree.begin(), topThree.end(), [](const auto& a, const auto& b) {
                return a.second < b.second;
            });

            // Replace it if current value is larger
            if(value > smallestElement->second)
            {
                *smallestElement = {key, value};
            }
        }

        // Part 2: Find the 3 least frequent numbers
        if(bottomThree.size() < 3)
        {
            bottomThree.push_back({key,value});
        }
        else
        {
            // Find the largest element in bottomThree
            auto largestElement = std::max_element(bottomThree.begin(), bottomThree.end(), [](const auto& a, const auto& b) {
                return a.second < b.second;
            });

            // Replace it if current value is smaller
            if(value < largestElement->second)
            {
                *largestElement = {key, value};
            }
        }
    }

    uint64_t answerP1 = 1;
    uint64_t answerP2 = 1;

    for(const auto& [key, value] : topThree)
    {
        answerP1 *= key;
    }

    for(const auto& [key, value] : bottomThree)
    {
        answerP2 *= key;
    }

    std::cout << answerP1 << std::endl;
    std::cout << answerP2 << std::endl;
}
