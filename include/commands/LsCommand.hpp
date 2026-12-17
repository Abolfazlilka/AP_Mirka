#pragma once
#include "command.hpp"

class LsCommand : public Command {
public:
    void execute(const std::vector<std::string>& args, Context& context) override;
};
