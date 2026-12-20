#include <iostream>
#include <sstream>
#include <string>
#include <map>
#include <stdexcept>

#include "commands/HelpCommand.hpp"
#include "commands/PwdCommand.hpp"
#include "core/context.hpp"
#include "filesystem/FileSystem.hpp"

int main() {
    FileSystem fs;
    std::stringstream input;
    std::stringstream output;

    Context context(fs, input, output);

    std::map<std::string, Command*> commands;

    PwdCommand pwd;
    HelpCommand help(commands);

    commands["pwd"] = &pwd;
    commands["help"] = &help;

    int passed = 0;
    int failed = 0;

    auto check = [&](bool condition, const std::string& name) {
        if (condition) {
            std::cout << "[PASS] HELP: " << name << "\n";
            ++passed;
        } else {
            std::cout << "[FAIL] HELP: " << name << "\n";
            ++failed;
        }
    };

    // Test 1: Display title
    help.execute({}, context);

    std::string result = output.str();

    check(
        result.find("Available commands:") != std::string::npos,
        "display title"
    );

    // Test 2: Display registered commands
    check(
        result.find("pwd") != std::string::npos,
        "display registered commands"
    );

    // Test 3: Display command description
    check(
        result.find(pwd.getDescription()) != std::string::npos,
        "display command description"
    );

    // Test 4: Display help itself
    check(
        result.find(help.getDescription()) != std::string::npos,
        "display help itself"
    );

    // Test 5: Alphabetical order
    check(
        result.find("help") < result.find("pwd"),
        "alphabetical order"
    );

    // Test 6: Dynamic command registry
    commands.erase("pwd");

    output.str("");
    output.clear();

    help.execute({}, context);

    check(
        output.str().find("pwd") == std::string::npos,
        "dynamic command registry"
    );

    // Test 7: Reject extra arguments
    bool exceptionThrown = false;

    try {
        help.execute({"pwd"}, context);
    } catch (const std::runtime_error& error) {
        exceptionThrown =
            std::string(error.what()) == "help: too many arguments";
    }

    check(
        exceptionThrown,
        "reject extra arguments"
    );

    std::cout << "\nPassed: " << passed << "\n";
    std::cout << "Failed: " << failed << "\n";

    return failed == 0 ? 0 : 1;
}