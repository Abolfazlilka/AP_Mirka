#include "shell/Tokenizer.hpp"

#include <cstddef>
#include <string>
#include <vector>

std::vector<std::string> Tokenizer::tokenize(
    const std::string &input)
{
    std::vector<std::string> tokens;
    std::string current;

    for (std::size_t i = 0; i < input.size(); i++)
    {
        char ch = input[i];

        if (ch != ' ')
        {
            current += ch;
        }
        else
        {
            if (!current.empty())
            {
                tokens.push_back(current);
                current.clear();
            }
        }
    }

    if (!current.empty())
    {
        tokens.push_back(current);
    }

    return tokens;
}
