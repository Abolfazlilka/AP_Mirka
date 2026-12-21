#include "commands/HelpCommand.hpp"
#include "core/context.hpp"
#include "core/Colors.hpp"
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

    out << context.color(Colors::BOLD)
        << context.color(Colors::WHITE)
        << "Available commands:"
        << context.color(Colors::RESET)
        << std::endl;

    for (const auto& command : commands) {
        out << context.color(Colors::CYAN)
            << std::left << std::setw(10) << command.first
            << context.color(Colors::RESET)
            << command.second->getDescription()
            << "\n";
    }

    out << std::right;
}