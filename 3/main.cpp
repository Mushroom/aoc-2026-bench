#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstdint>

constexpr int32_t squareSize = 141;

int main(int argc, char* argv[])
{
#if !NDEBUG
    std::cout << "[DEBUG] Loading file from: " << argv[1] << std::endl;
#endif

    // Read input file
    std::ifstream inputFileStream(argv[1]);

    // Load input into a flat grid
    std::vector<char> input;
    input.reserve(squareSize * squareSize);
    std::string inputLine;
    while(std::getline(inputFileStream, inputLine))
    {
        input.insert(input.end(), inputLine.begin(), inputLine.end());
    }

    std::vector<std::pair<int32_t, int32_t>> trees;
    trees.reserve(squareSize * squareSize);

    uint32_t totalSquaresP1 = 0;
    uint32_t totalSquaresP2 = 0;

    // Loop through each row
    for(int32_t y = 0; y < squareSize; ++y)
    {
        // Loop through each character in the row, scan for #
        for(int32_t x = 0; x < squareSize; ++x)
        {
            if(input[y * squareSize + x] == '#')
            {
                trees.push_back({x, y});
            }
        }
    }

    // Now work out gradients
    for(size_t i = 0; i < trees.size(); ++i)
    {
        for(size_t j = i + 1; j < trees.size(); ++j)
        {
            if(trees[i].first < trees[j].first)
            {
                const int32_t dx = trees[j].first - trees[i].first;
                const int32_t dy = trees[j].second - trees[i].second;

                const int32_t firstX = trees[i].first - dy;
                const int32_t firstY = trees[i].second + dx;
                const int32_t secondX = trees[j].first - dy;
                const int32_t secondY = trees[j].second + dx;
                const int32_t minY = dy >= 0 ? firstY : secondY;
                const int32_t maxY = dy >= 0 ? secondY : firstY;

                if(firstX >= 0 && secondX < squareSize &&
                   minY >= 0 && maxY < squareSize &&
                   input[firstY * squareSize + firstX] == '#' &&
                   input[secondY * squareSize + secondX] == '#')
                {
                    if(dy == 0)
                    {
                        totalSquaresP1++;
                    }

                    totalSquaresP2++;
                }
            }
        }
    }

    std::cout << totalSquaresP1 << '\n';
    std::cout << totalSquaresP2 << '\n';
}
