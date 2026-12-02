#include <iostream>
#include <fstream>
#include <string>

enum Colour
{
    RED = 0,
    ORANGE = 1,
    YELLOW = 2,
    GREEN = 3,
    BLUE = 4,
    VIOLET = 5,
};

Colour charToColour(char c)
{
    switch(c)
    {
        case 'r': return RED;
        case 'o': return ORANGE;
        case 'y': return YELLOW;
        case 'g': return GREEN;
        case 'b': return BLUE;
        case 'v': return VIOLET;
    }
}

// Work out the distance to the next instruction
void Part1(std::string inputLine)
{
    Colour currentColour = RED;
    uint64_t currentTravelledDistance = 0;

    // GO through the input and work out how far it needs to go each time
    for(char waypoint : inputLine)
    {
        Colour waypointColour = charToColour(waypoint);
        int difference = waypointColour - currentColour;

        // Add 6, as we have wrapped around - we are guaranteed to only wrap around once
        if(difference <= 0)
        {
            difference += 6;
        }

        currentTravelledDistance += difference;

        currentColour = waypointColour;
    }

    std::cout << currentTravelledDistance << std::endl;
}

void Part2(std::string inputLine)
{
    // Count the start position once, then add 6 for each remaining (n-1) position.
    std::cout << (inputLine.length() - 1) * 6 + 1 << std::endl;
}

int main(int argc, char* argv[])
{
#if !NDEBUG
    std::cout << "[DEBUG] Loading file from: " << argv[1] << std::endl;
#endif

    // Read input file
    std::ifstream inputFileStream(argv[1]);

    // Load input string
    std::string inputLine;
    std::getline(inputFileStream, inputLine);

    Part1(inputLine);
    Part2(inputLine);
}
