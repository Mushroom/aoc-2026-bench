#include <iostream>
#include <fstream>
#include <string>
#include <array>
#include <cstdint>

enum Colour
{
    RED = 0,
    ORANGE = 1,
    YELLOW = 2,
    GREEN = 3,
    BLUE = 4,
    VIOLET = 5,
};

constexpr std::array<int, 256> makeColourTable() {
    std::array<int, 256> table{};
    table[static_cast<unsigned char>('r')] = RED;
    table[static_cast<unsigned char>('o')] = ORANGE;
    table[static_cast<unsigned char>('y')] = YELLOW;
    table[static_cast<unsigned char>('g')] = GREEN;
    table[static_cast<unsigned char>('b')] = BLUE;
    table[static_cast<unsigned char>('v')] = VIOLET;
    return table;
}

inline constexpr auto colourTable = makeColourTable();

// Work out the distance to the next instruction
void Part1(std::string& inputLine)
{
    Colour currentColour = RED;
    uint64_t currentTravelledDistance = 0;

    // Go through the input and work out how far it needs to go each time
    for(char waypoint : inputLine)
    {
        const int waypointColour = colourTable[waypoint];
        const int difference = waypointColour - currentColour;

        const int step = difference + (difference <= 0 ? 6 : 0);

        currentTravelledDistance += static_cast<uint64_t>(step);

        currentColour = (Colour)waypointColour;
    }

    std::cout << currentTravelledDistance << '\n';
}

inline void Part2(std::string& inputLine)
{
    // Count the start position once, then add 6 for each remaining (n-1) position.
    std::cout << (inputLine.length() - 1) * 6 + 1 << '\n';
}

int main(int argc, char* argv[])
{
#if !NDEBUG
    std::cout << "[DEBUG] Loading file from: " << argv[1] << '\n';
#endif

    // Read input file
    std::ifstream inputFileStream(argv[1]);

    // Load input string
    std::string inputLine;
    std::getline(inputFileStream, inputLine);

    Part1(inputLine);
    Part2(inputLine);
}
