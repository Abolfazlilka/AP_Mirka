#include "commands/PwdCommand.hpp"
#include <stdexcept>

#include "core/context.hpp"
#include "core/Colors.hpp"

void PwdCommand::execute(const std::vector<std::string>& args, Context& context) {
    if (!args.empty()) {
        throw std::runtime_error("pwd: too many arguments");
    }

    std::string s = context.getFileSystem().getCurrentPath();

    context.getOutput() << context.color(Colors::BOLD)<< context.color(Colors::MAGENTA)<< s<< context.color(Colors::RESET)<< "\n";
}

std::string PwdCommand::getDescription() const {
    return "Print the current working directory.";
}