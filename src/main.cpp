#include <iostream>
#include "shell/Tokenizer.hpp"
#include "shell/Shell.hpp"

int main() {

    // Shell test - Abol

    Shell shell(std::cin, std::cout);
    shell.run();

    // Tokenizer test - Abol

    /*
    std::string input;

    while (true) {

        std::cout << "Mirka $ ";

        if (!std::getline(std::cin, input)) {
            break;
        }

        if (input == "exit") {
            break;
        }

        auto tokens = Tokenizer::tokenize(input);

        std::cout << "Token count: " << tokens.size() << '\n';

        for (const auto &token : tokens) {
            std::cout << "[" << token << "]\n";
        }
    }
    */

    return 0;
}