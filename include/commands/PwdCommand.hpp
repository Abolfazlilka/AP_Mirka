#pragma once

#include "commands/command.hpp"

class PwdCommand : public Command {
public:
    void execute(const std::vector<std::string>& args, Context& context) override;
};