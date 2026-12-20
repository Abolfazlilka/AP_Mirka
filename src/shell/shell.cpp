#include "shell/shell.hpp"

#include "commands/PwdCommand.hpp"
#include "commands/CdCommand.hpp"
#include "commands/FileCommand.hpp"
#include "commands/LsCommand.hpp"
#include "commands/MvCommand.hpp"
#include "commands/NanoCommand.hpp"
#include "commands/HelpCommand.hpp"

Shell::Shell(Context& ctx)
    : context(ctx) {

    registerCommand("pwd", new PwdCommand());
    registerCommand("cd", new CdCommand());
    registerCommand("ls", new LsCommand());
    registerCommand("exit", new ExitCommand());
    registerCommand("file", new FileCommand());
    registerCommand("mv", new MvCommand());
    registerCommand("nano", new NanoCommand());
    registerCommand("help", new HelpCommand(commands));

}

Shell::~Shell() {
    for (auto& item : commands) {
        delete item.second;
    }
}

std::string Shell::generatePrompt() const {
    std::string path = context.getFileSystem().getCurrentPath();
    std::string home = "/home/ali";

    if (path == home) {
        path = "~";
    }
    else if (path.find(home + "/") == 0) {
        path = "~" + path.substr(home.size());
    }

    return userName +"@linux-sim:" + path + "$ ";
}

void Shell::registerCommand(const std::string& name, Command* cmd) {
    auto it = commands.find(name);

    if (it != commands.end()) {
        if (it->second != cmd) {
            delete it->second;
            it->second = cmd;
        }
    } else {
        commands[name] = cmd;
    }
}

void Shell::tildeExpansion(std::vector<std::string>& args) const {

    for (auto& arg : args) {
        if (arg == "~") {
            arg = "/home/ali";
        }
        else if (arg.find("~/") == 0) {
            arg = "/home/ali" + arg.substr(1);
        }
    }
}

void Shell::run() {
    std::string line;

    auto& input = context.getInput();
    auto& output = context.getOutput();

    while (context.isRunning()) {

        output << generatePrompt() << std::flush;

        if (!std::getline(input, line)) {
            context.stop();
            break;
        }

        try {
            auto tokens = Tokenizer::tokenize(line);

            if (tokens.empty()) {
                continue;
            }

            std::string commandName = tokens[0];

            std::vector<std::string> args;

            for (std::size_t i = 1; i < tokens.size(); i++) {
                args.push_back(tokens[i]);
            }
            
            tildeExpansion(args);
            wildcard::expand(args, context.getFileSystem());

            auto it = commands.find(commandName);

            if (it == commands.end()) {
                output << "bash: " << commandName
                       << ": command not found\n";
                continue;
            }

            Command* command = it->second;

            command->execute(args, context);
        }
        catch (const std::exception& e) {
            output << e.what() << '\n';
        }
    }
}
