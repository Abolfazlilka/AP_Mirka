#pragma once
#include <iostream>
#include <vector>
#include "commands/command.hpp"
#include "core/context.hpp"

class ClearCommand : public Command {
public:
    void execute(const std::vector<std::string>& args, Context& context) override;
};