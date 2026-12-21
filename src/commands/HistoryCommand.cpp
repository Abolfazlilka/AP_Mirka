#include "commands/HistoryCommand.hpp"
#include "core/context.hpp"
#include <stdexcept>
#include <iomanip>


void HistoryCommand::execute(const std::vector<std::string> &args, Context &context) {
    auto& out = context.getOutput();
    if (!args.empty()) {
        throw std::runtime_error("history: too many arguments");
    }
    const auto& history = context.getHistory();
    for (std::size_t i = 0; i < history.size(); ++i) {
        out << std::right << std::setw(5) << i + 1 << "  " << history[i] << '\n';
    }

}

std::string HistoryCommand::getDescription() const {
    return "Display the command history.";
}
