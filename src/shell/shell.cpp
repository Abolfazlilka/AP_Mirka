#include <ostream>

#include "shell/Shell.hpp"
#include "shell/Tokenizer.hpp"

#include <string>
#include <vector>

Shell::Shell(std::istream &input, std::ostream &output)
    : input(input), output(output) {
}

void Shell::run() const {
    std::string line;

    while (true) {
        output << "Mirka@linux-sim:~$ " << std::flush;
        if (!std::getline(input, line)) {
            break;
        }
        std::vector<std::string> tokens = Tokenizer::tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        for (const auto &token: tokens) {
            output << "[" << token << "]" << '\n';
        }
    }
}
