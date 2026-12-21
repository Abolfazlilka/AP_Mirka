#include "shell/shell.hpp"
#include "core/Colors.hpp"

#include "commands/PwdCommand.hpp"
#include "commands/CdCommand.hpp"
#include "commands/FileCommand.hpp"
#include "commands/LsCommand.hpp"
#include "commands/MvCommand.hpp"
#include "commands/NanoCommand.hpp"
#include "commands/HelpCommand.hpp"
#include "commands/ClearCommand.hpp"
#include "commands/TreeCommand.hpp"
#include "commands/HistoryCommand.hpp"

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
    //registerCommand("clear", new ClearCommand());
    registerCommand("tree", new TreeCommand());
    registerCommand("history", new HistoryCommand());
}

Shell::~Shell() {
    for (auto& item : commands) {
        delete item.second;
    }
}

std::string Shell::generatePrompt() const {
    std::string path = context.getFileSystem().getCurrentPath();

    if (path == "/home/ali") {
        path = "~";
    }
    else if (path.find("/home/ali/") == 0) {
        path = "~" + path.substr(9);
    }

    return std::string(Colors::BOLD)
       + Colors::CYAN
       + userName
       + "@linux-sim"
       + Colors::RESET
       + Colors::GRAY
       + ":"
       + Colors::RESET
       + Colors::BOLD
       + Colors::MAGENTA
       + path
       + Colors::RESET
       + Colors::WHITE
       + "$ "
       + Colors::RESET;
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

    //ClearCommand clear;
    //clear.execute({}, context);

    printBanner();

    std::string line;

    auto& input = context.getInput();
    auto& output = context.getOutput();

    while (context.isRunning()) {

        output << generatePrompt() << std::flush;

        if (!std::getline(input, line)) {
            context.stop();
            break;
        }

        if (line.find_first_not_of(" \t\r\n") != std::string::npos) {
            context.addHistory(line);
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
                output << Colors::RED
                       << "bash: " << commandName
                       << ": command not found"
                       << Colors::RESET << '\n';
                continue;
            }

            Command* command = it->second;

            command->execute(args, context);
        }
        catch (const std::exception& e) {
            output << Colors::RED
                   << e.what()
                   << Colors::RESET << '\n';
        }
    }
}

void Shell::printBanner() const {
    auto& output = context.getOutput();

    output << "\n"
           << "\033[38;2;34;211;238m"
           << "███╗   ███╗██╗██████╗ ██╗  ██╗ █████╗ \n"
           << "\033[38;2;56;189;248m"
           << "████╗ ████║██║██╔══██╗██║ ██╔╝██╔══██╗\n"
           << "\033[38;2;96;165;250m"
           << "██╔████╔██║██║██████╔╝█████╔╝ ███████║\n"
           << "\033[38;2;129;140;248m"
           << "██║╚██╔╝██║██║██╔══██╗██╔═██╗ ██╔══██║\n"
           << "\033[38;2;167;139;250m"
           << "██║ ╚═╝ ██║██║██║  ██║██║  ██╗██║  ██║\n"
           << "\033[38;2;192;132;252m"
           << "╚═╝     ╚═╝╚═╝╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝\n"
           << "\033[0m"
           << "\n"
           << "\033[38;2;148;163;184m"
           << "Welcome to Mirka Linux Simulator\n"
           << "\033[0m"
           << "\n"
           << std::flush;
}