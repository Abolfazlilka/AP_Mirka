#pragma once
#include <string>
#include <vector>
#include <cstddef>
#include <cctype>

class Tokenizer {
public:
    static std::vector<std::string> tokenize(
        const std::string &input
    );
};
