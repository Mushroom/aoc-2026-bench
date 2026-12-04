#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstddef>

std::size_t MinimumInstructionCount(const std::string& barcode)
{
    // Remember the first non-"?" character seen at each repeating position.
    // Keep track of which pattern length stored it, so these lists needn't be cleared.
    std::vector<char> expectedCharacters(barcode.size());
    std::vector<std::size_t> lastSeenCandidate(barcode.size(), 0);

    // Evaluate each possible length of pattern
    for (std::size_t candidateSize = 1; candidateSize <= barcode.size(); ++candidateSize)
    {
        bool matches = true;
        std::size_t patternPosition = 0;
        // Check that characters in the same position of the repeating pattern agree.
        for (std::size_t position = 0; position < barcode.size(); ++position)
        {
            const char character = barcode[position];
            if (character != '?')
            {
                if (lastSeenCandidate[patternPosition] != candidateSize)
                {
                    expectedCharacters[patternPosition] = character;
                    lastSeenCandidate[patternPosition] = candidateSize;
                }
                else if (character != expectedCharacters[patternPosition])
                {
                    matches = false;
                    break;
                }
            }

            ++patternPosition;
            if (patternPosition == candidateSize)
            {
                patternPosition = 0;
            }
        }

        if (matches)
        {
            return candidateSize;
        }
    }

    return barcode.size();
}

int main(int argc, char* argv[])
{
#if !NDEBUG
    std::cout << "[DEBUG] Loading file from: " << argv[1] << std::endl;
#endif

    // Read input file
    std::ifstream inputFileStream(argv[1]);

    // Load input into vector of strings
    std::vector<std::string> input;
    std::string inputLine;
    while(std::getline(inputFileStream, inputLine))
    {
        input.emplace_back(inputLine);
    }

    std::size_t answerP1 = 0;
    std::string inputAsSingleLine;
    // Reserve 32k characters to avoid reallocation
    inputAsSingleLine.reserve(32000);
    for(std::string& line : input)
    {
        answerP1 += MinimumInstructionCount(line);
        inputAsSingleLine += line;
    }

    std::cout << answerP1 << '\n';
    std::cout << MinimumInstructionCount(inputAsSingleLine) << '\n';
}
