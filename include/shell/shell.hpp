#pragma once
#include "core/context.hpp"
#include "commands/command.hpp"
#include "shell/Tokenizer.hpp"
#include "shell/Wildcard.hpp"
#include "commands/ExitCommand.hpp"
#include <map>
#include <string>

class Shell {
private:
    Context &context;
    std::map<std::string, Command *> commands;
    void registerCommand(
        const std::string &name,
        Command *command
    );
    std::string userName = "Mirka";
    void printBanner() const;

public:
    explicit Shell(Context &context);
    ~Shell();
    Shell(const Shell &) = delete;
    Shell &operator=(const Shell &) = delete;
    std::string generatePrompt() const;
    void tildeExpansion(std::vector<std::string>& args) const;
    void run();
};
