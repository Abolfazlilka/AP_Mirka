#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "shell/shell.hpp"
#include "filesystem/FileSystem.hpp"

class TestCommand : public Command {
public:
    void execute(const std::vector<std::string>& args,
                 Context& context) override {

        for (const auto& arg : args) {
            context.getOutput() << "[" << arg << "]\n";
        }
    }
};

class ErrorCommand : public Command {
public:
    void execute(const std::vector<std::string>& args,
                 Context& context) override {

        throw std::runtime_error("Test exception");
    }
};

void check(bool condition, const std::string& testName) {
    if (!condition) {
        throw std::runtime_error("[FAIL] " + testName);
    }

    std::cout << "[PASS] " << testName << '\n';
}

int main() {
    try {
        FileSystem fs;

        std::istringstream input(
            "\n"
            "test hello world\n"
            "test ~ ~/ ~/Documents\n"
            "test / file~ ~abc abc~/test\n"
            "unknown\n"
            "error\n"
            "test after-error\n"
        );

        std::ostringstream output;

        Context context(fs, input, output);

        Shell shell(context);

        shell.registerCommand("test", new TestCommand());
        shell.registerCommand("error", new ErrorCommand());

        shell.run();

        const std::string result = output.str();

        check(
            result.find("Mirka@linux-sim:~$ ")
                != std::string::npos,
            "Dynamic prompt"
        );

        check(
            result.find("[hello]\n[world]\n")
                != std::string::npos,
            "Command dispatch and tokenization"
        );

        check(
            result.find(
                "[/home/ali]\n"
                "[/home/ali/]\n"
                "[/home/ali/Documents]\n"
            ) != std::string::npos,
            "Tilde expansion"
        );

        check(
            result.find(
                "[/]\n"
                "[file~]\n"
                "[~abc]\n"
                "[abc~/test]\n"
            ) != std::string::npos,
            "Non-tilde arguments remain unchanged"
        );

        check(
            result.find("bash: unknown: command not found")
                != std::string::npos,
            "Unknown command handling"
        );

        check(
            result.find("bash: : command not found")
                == std::string::npos,
            "Empty input handling"
        );

        check(
            result.find("Test exception")
                != std::string::npos,
            "Exception handling"
        );

        check(
            result.find("[after-error]")
                != std::string::npos,
            "Shell continues after exception"
        );

        check(
            !context.isRunning(),
            "EOF handling"
        );

        std::cout << "\nAll Shell tests passed!\n";

        return 0;

    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}