#include "commands/ExitCommand.hpp"

void ExitCommand::execute(const std::vector<std::string>& args, Context& context) {
    if (!args.empty()) {
        throw std::runtime_error("exit: too many arguments");
    }

    context.stop();
}

std::string ExitCommand::getDescription() const {
    return "Exit the shell.";
}
