#include "commands/ExitCommand.hpp"

void exitCommand::execute(const std::vector<std::string>& args, Context& context) {
    if (!args.empty()) {
        throw std::runtime_error("exit: too many arguments");
    }

    context.stop();
}
