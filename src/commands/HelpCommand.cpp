#include "commands/HelpCommand.hpp"
#include "core/context.hpp"
#include <stdexcept>
#include <iomanip>

HelpCommand::HelpCommand(const std::map<std::string, Command *> &commands) : commands(commands) {

}

std::string HelpCommand::getDescription() const {
    return "Display available commands and their descriptions.";
}

void HelpCommand::execute(const std::vector<std::string> &args, Context &context) {
    auto& out = context.getOutput();
    if (!args.empty()) {
        throw std::runtime_error("help: too many arguments");
    }

    out << "Available commands:" << std::endl;

    for (const auto& command : commands) {
        out << std::left << std::setw(10) << command.first << command.second->getDescription() << "\n";
    }
    out << std::right;
}
