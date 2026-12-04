#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstddef>

std::size_t MinimumInstructionCount(const std::string& barcode)
{
    // Evaluate each possible length of pattern
    for (std::size_t candidateSize = 1; candidateSize <= barcode.size(); ++candidateSize)
    {
        // Scan into the offset - do all non "?" characters match?
        bool matches = true;
        for (std::size_t offset = 0; offset < candidateSize && matches; ++offset)
        {
            char expectedCharacter = '\0';

            for (std::size_t position = offset; position < barcode.size(); position += candidateSize)
            {
                const char character = barcode[position];
                if (character == '?')
                {
                    continue;
                }

                if (expectedCharacter == '\0')
                {
                    expectedCharacter = character;
                }
                else if (character != expectedCharacter)
                {
                    matches = false;
                    break;
                }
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
    for(std::string line : input)
    {
        answerP1 += MinimumInstructionCount(line);
        inputAsSingleLine += line;
    }

    std::cout << answerP1 << '\n';
    std::cout << MinimumInstructionCount(inputAsSingleLine) << '\n';
}
