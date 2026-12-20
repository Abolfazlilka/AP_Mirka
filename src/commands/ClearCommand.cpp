#include "commands/ClearCommand.hpp"

void ClearCommand::execute(const std::vector<std::string>& args,Context& context) {

    context.getOutput() << "\033[2J\033[H" << std::flush;
}