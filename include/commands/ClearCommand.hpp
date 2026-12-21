#pragma once
#include <iostream>
#include <vector>
#include "Command.hpp"
#include "core/context.hpp"

class ClearCommand : public Command {
public:
    void execute(const std::vector<std::string>& args, Context& context) override;
    std::string getDescription() const override;
};