#pragma once
#include "command.hpp"

class FileCommand : public Command {
public:
    void execute(const std::vector<std::string> &args, Context &context) override;
};
