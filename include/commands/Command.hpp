#pragma once
#include <string>
#include <vector>

class Context;

class Command {
public:
    virtual ~Command() = default;
    virtual void execute(const std::vector<std::string> &args,Context &context) = 0;
    virtual std::string getDescription() const = 0;
};
