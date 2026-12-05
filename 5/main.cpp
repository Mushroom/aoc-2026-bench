#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <ranges>
#include <format>
#include <array>

class Button
{
    public:
        enum ButtonType
        {
            Append,
            Multiply,
            IntDivide,
            Replace,
            Octal,
            Backspace
        };

        ButtonType type;
        int number1 = 0;
        int number2 = 0;
};

int PerformButtonAction(int currentNumber, Button button)
{
    switch(button.type)
    {
        case Button::Append:
            return currentNumber * 10 + button.number1;
        case Button::Multiply:
            return currentNumber * button.number1;
        case Button::IntDivide:
            return currentNumber / button.number1;
        case Button::Replace:
            {
                std::string currentNumberStr = std::to_string(currentNumber);
                for(char& digit : currentNumberStr)
                {
                    if(digit - '0' == button.number1)
                    {
                        digit = '0' + button.number2;
                    }
                }
                return std::stoi(currentNumberStr);
            }

        case Button::Octal:
            return std::stoi(std::format("{:o}", currentNumber));
        case Button::Backspace:
            return currentNumber / 10;
    }

    return currentNumber;
}

int main(int argc, char* argv[])
{
#if !NDEBUG
    std::cout << "[DEBUG] Loading file from: " << argv[1] << std::endl;
#endif

    // Read input file
    std::ifstream inputFileStream(argv[1]);

    std::string inputLine;
    std::getline(inputFileStream, inputLine);

    std::vector<Button> buttons = {
        { Button::Octal },
        { Button::Backspace }
    };

    for(const auto element : std::views::split(inputLine, ' '))
    {
        if(std::isdigit(element[1]))
        {
            if(element[2] == ']')
            {
                buttons.push_back(Button{Button::Append, element[1] - '0'});
            }
            else if(element[2] == '-')
            {
                buttons.push_back(Button{Button::Replace, element[1] - '0', element[4] - '0'});
            }
        }
        else if(element[1] == '*')
        {
            buttons.push_back(Button{Button::Multiply, element[2] - '0'});
        }
        else if(element[1] == '/')
        {
            buttons.push_back(Button{Button::IntDivide, element[2] - '0'});
        }
    }

    constexpr int StateCount = 10000;
    std::array<bool, StateCount> found {};
    found[0] = true;
    uint32_t part1 = 0;

    std::vector<uint32_t> untried;
    std::vector<uint32_t> reachableNow = {0};

    for (int presses = 0; presses < 3; ++presses)
    {
        std::vector<uint32_t> reachableNext;

        for (uint32_t state : reachableNow)
        {
            for (const Button& button : buttons)
            {
                int nextState = PerformButtonAction(state, button);
                if (nextState < 0 || nextState >= StateCount || found[nextState])
                    continue;

                found[nextState] = true;
                part1 += nextState;
                untried.push_back(nextState);
                reachableNext.push_back(nextState);
            }
        }

        reachableNow = std::move(reachableNext);
    }

    std::cout << part1 << '\n';

    auto part2 = part1;

    while(!untried.empty())
    {
        auto currentState = untried.back();
        untried.pop_back();

        for(Button b : buttons)
        {
            int nextState = PerformButtonAction(currentState, b);
            if (nextState < 0 || nextState >= StateCount || found[nextState])
                continue;

            found[nextState] = true;
            untried.push_back(nextState);
            part2 += nextState;
        }
    }

    std::cout << part2 << '\n';
}
