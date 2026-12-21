#pragma once
#include "command.hpp"

class HistoryCommand : public Command {
public:
    void execute(const std::vector<std::string> &args, Context &context) override;
    std::string getDescription() const override;

};

