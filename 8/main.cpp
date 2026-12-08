#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>

int64_t CalculateMirroredIndex(int64_t position, int64_t prefixLength)
{
    if(position <= prefixLength)
        return position;

    position -= prefixLength;

    int64_t low = 1;
    int64_t high = 4294967296LL;
    int64_t ringSize = 1;
    while (low <= high)
    {
        int64_t middle = low + (high - low) / 2;
        int64_t triangular = (middle % 2 == 0)
            ? (middle / 2) * (middle + 1)
            : middle * ((middle + 1) / 2);
        if (triangular >= position)
        {
            ringSize = middle;
            high = middle - 1;
        }
        else
        {
            low = middle + 1;
        }
    }

    int64_t triangular = (ringSize % 2 == 0)
        ? (ringSize / 2) * (ringSize + 1)
        : ringSize * ((ringSize + 1) / 2);
    int64_t ringEnd = triangular - (ringSize - 1);
    return (ringSize * 2 - 1) - (position - ringEnd);
}

std::string GetPassword(const std::string& seed, int32_t passwordStart, int32_t passwordLength, int64_t offset)
{
    std::string outputString;
    outputString.reserve(passwordLength);
    for (int64_t i = 0; i < passwordLength; ++i)
    {
        int64_t outputIndex = CalculateMirroredIndex(i + passwordStart + offset, seed.length());
        while (outputIndex > seed.length())
        {
            outputIndex = CalculateMirroredIndex(outputIndex, seed.length());
        }

        outputString += seed[outputIndex - 1];
    }

    return outputString;
}

int main(int argc, char* argv[])
{
#if !NDEBUG
    std::cout << "[DEBUG] Loading file from: " << argv[1] << std::endl;
#endif

    // Read input file
    std::ifstream inputFileStream(argv[1]);

    std::string seed;
    int32_t passwordStart;
    int32_t passwordLength;
    std::string inputLine;
    std::size_t lineNumber = 0;
    while(std::getline(inputFileStream, inputLine))
    {
        switch(lineNumber++)
        {
            case 0: seed = inputLine.substr(inputLine.find(' ') + 1); break;
            case 1: passwordStart = std::stoi(inputLine.substr(inputLine.rfind(' ') + 1)); break;
            case 2: passwordLength = std::stoi(inputLine.substr(inputLine.rfind(' ') + 1)); break;
        }
    }

    std::cout << GetPassword(seed, passwordStart, passwordLength, 0) << '\n';
    std::cout << GetPassword(seed, passwordStart, passwordLength, 100000000000000) << '\n';
}
