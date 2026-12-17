#include "commands/ExitCommand.hpp"
#include "core/context.hpp"
#include "filesystem/FileSystem.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

int passed = 0;
int failed = 0;

void check(bool condition, const std::string& testName) {
    if (condition) {
        std::cout << "[PASS] " << testName << '\n';
        passed++;
    } else {
        std::cout << "[FAIL] " << testName << '\n';
        failed++;
    }
}

bool checkException(ExitCommand& command,
                    Context& context,
                    const std::vector<std::string>& args) {
    try {
        command.execute(args, context);
    } catch (const std::runtime_error& e) {
        return std::string(e.what()) ==
               "exit: too many arguments";
    } catch (...) {
        return false;
    }

    return false;
}

int main() {
    ExitCommand command;

    // Test 1 and 2
    {
        FileSystem fs;
        std::istringstream input;
        std::ostringstream output;
        Context context(fs, input, output);

        command.execute({}, context);

        check(!context.isRunning(),
              "Exit stops the program");

        check(output.str().empty(),
              "Exit produces no output");
    }

    // Test 3 and 4
    {
        FileSystem fs;
        std::istringstream input;
        std::ostringstream output;
        Context context(fs, input, output);

        check(checkException(command, context, {"1"}),
              "Exit rejects one argument");

        check(context.isRunning(),
              "Program continues after invalid exit");
    }

    // Test 5 and 6
    {
        FileSystem fs;
        std::istringstream input;
        std::ostringstream output;
        Context context(fs, input, output);

        check(checkException(command, context, {"a", "b"}),
              "Exit rejects multiple arguments");

        check(context.isRunning(),
              "Program continues after multiple arguments");
    }

    // Test 7
    {
        FileSystem fs;
        std::istringstream input;
        std::ostringstream output;
        Context context(fs, input, output);

        check(checkException(command, context, {"0"}),
              "Exit rejects zero as an argument");
    }

    // Test 8
    {
        FileSystem fs;
        std::istringstream input;
        std::ostringstream output;
        Context context(fs, input, output);

        bool error = checkException(command, context, {"1"});
        bool running = context.isRunning();

        command.execute({}, context);

        check(error && running && !context.isRunning(),
              "Valid exit works after invalid exit");
    }

    std::cout << "\n-------------------------\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';

    if (failed == 0) {
        std::cout << "All Exit tests passed!\n";
    }

    return failed == 0 ? 0 : 1;
}