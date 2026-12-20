#pragma once
#include "Command.hpp"
#include "core/context.hpp"
#include <stdexcept>

class ExitCommand : public Command {
public:
    void execute(const std::vector<std::string>& args, Context& context) override;
    std::string getDescription() const override;
};