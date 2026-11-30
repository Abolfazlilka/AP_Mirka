#include "shell/Tokenizer.hpp"

std::vector<std::string> Tokenizer::tokenize(const std::string &input) {
    
    std::vector<std::string> tokens;
    std::string current;

    for (char ch: input) {
        if (!std::isspace(static_cast<unsigned char>(ch))) {
            current += ch;
        } else {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        }
    }

    if (!current.empty()) {
        tokens.push_back(current);
    }

    return tokens;
}
