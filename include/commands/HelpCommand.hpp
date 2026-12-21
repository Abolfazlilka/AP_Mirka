#pragma once
#include "Command.hpp"
#include <map>

class HelpCommand : public Command {
public:
    explicit HelpCommand(const std::map<std::string, Command* >& commands);
    void execute(const std::vector<std::string> &args, Context &context) override;

    std::string getDescription() const override;

private:
    const std::map<std::string, Command*>& commands;
};
