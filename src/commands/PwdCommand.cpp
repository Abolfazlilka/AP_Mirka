#include "commands/PwdCommand.hpp"
#include <stdexcept>

#include "core/context.hpp"

void PwdCommand::execute(const std::vector<std::string>& args, Context& context) {
    if (!args.empty()) {
        throw std::runtime_error("pwd: too many arguments");
    }

    std::string s = context.getFileSystem().getCurrentPath();
    context.getOutput() << s << "\n";
}
