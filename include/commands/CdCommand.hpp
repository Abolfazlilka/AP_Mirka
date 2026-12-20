#pragma once

#include "commands/command.hpp"

class CdCommand : public Command {
public:
    void execute(const std::vector<std::string>& args, Context& context) override;
    std::string getDescription() const override;
};
