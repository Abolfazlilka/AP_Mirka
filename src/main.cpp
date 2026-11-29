#include <iostream>
#include <string>
#include <vector>
#include "shell/Tokenizer.hpp"

int main()
{
    std::string input;

    while (true)
    {
        std::cout << "Mirka $ ";

        if (!std::getline(std::cin, input))
        {
            break;
        }

        if (input == "exit")
        {
            break;
        }

        std::vector<std::string> tokens =
            Tokenizer::tokenize(input);

        std::cout << "Token count: " << tokens.size() << '\n';

        for (const std::string &token : tokens)
        {
            std::cout << "[" << token << "]\n";
        }
    }

    return 0;
}