#pragma once
#include "commands/command.hpp"
#include "filesystem/PathResolver.hpp"
#include "filesystem/Directory.hpp"
#include "filesystem/File.hpp"
#include "core/context.hpp"
#include <stdexcept>
#include <string>
#include <memory>

class NanoCommand : public Command {
public:
    void execute(const std::vector<std::string>& args, Context& context) override;
    std::string getDescription() const override;
};