#pragma once
#include "commands/command.hpp"
#include "core/context.hpp"
#include "filesystem/PathResolver.hpp"
#include <stdexcept>
#include <string>
#include <vector>
#include <memory>

class MvCommand : public Command {
public:
    void execute(const std::vector<std::string>& args, Context& context) override;
    std::string getDescription() const override;
};
