#include "commands/ClearCommand.hpp"
#include "core/context.hpp"
#include "core/Banner.hpp"

void ClearCommand::execute(
    const std::vector<std::string>& args,
    Context& context
) {
    auto& output = context.getOutput();

    output << "\033[2J\033[3J\033[H" << std::flush;

    if (context.isBannerEnabled()) {
        printBanner(output, context.isColorEnabled());
    }
}

std::string ClearCommand::getDescription() const {
    return "Clear the terminal screen.";
}