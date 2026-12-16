
#include "commands/PwdCommand.hpp"
#include "core/context.hpp"
#include "filesystem/FileSystem.hpp"
#include "filesystem/Directory.hpp"

#include <iostream>
#include <sstream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include <functional>

// ----------------------------------------
// Test utilities
// ----------------------------------------

void check(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void runTest(
    const std::string& name,
    const std::function<void()>& test,
    int& passed,
    int& failed
) {
    try {
        test();
        std::cout << "[PASS] " << name << '\n';
        ++passed;
    }
    catch (const std::exception& e) {
        std::cout << "[FAIL] " << name << '\n';
        std::cout << "       " << e.what() << '\n';
        ++failed;
    }
}

std::shared_ptr<Directory> getDirectory(
    const std::shared_ptr<Directory>& parent,
    const std::string& name
) {
    auto node = parent->findChild(name);
    auto directory = std::dynamic_pointer_cast<Directory>(node);

    check(directory != nullptr, name + " is not a directory");
    return directory;
}

// ----------------------------------------
// Main
// ----------------------------------------

int main() {
    FileSystem fs;
    PwdCommand pwd;

    std::istringstream input;

    int passed = 0;
    int failed = 0;

    // Expected directories

    auto root = fs.getRoot();

    auto home = getDirectory(root, "home");
    auto ali = getDirectory(home, "ali");
    auto documents = getDirectory(ali, "Documents");

    // ----------------------------------------
    // 1. Initial current directory
    // ----------------------------------------

    runTest("PWD: initial current directory", [&]() {
        fs.setCurrentDirectory(ali);

        std::ostringstream output;
        Context context(fs, input, output);

        pwd.execute({}, context);

        check(
            output.str() == "/home/ali\n",
            "Incorrect output for initial directory"
        );
    }, passed, failed);

    // ----------------------------------------
    // 2. Root directory
    // ----------------------------------------

    runTest("PWD: root directory", [&]() {
        fs.setCurrentDirectory(root);

        std::ostringstream output;
        Context context(fs, input, output);

        pwd.execute({}, context);

        check(
            output.str() == "/\n",
            "Incorrect output for root directory"
        );
    }, passed, failed);

    // ----------------------------------------
    // 3. Nested directory
    // ----------------------------------------

    runTest("PWD: nested directory", [&]() {
        fs.setCurrentDirectory(documents);

        std::ostringstream output;
        Context context(fs, input, output);

        pwd.execute({}, context);

        check(
            output.str() == "/home/ali/Documents\n",
            "Incorrect output for nested directory"
        );
    }, passed, failed);

    // ----------------------------------------
    // 4. Output ends with newline
    // ----------------------------------------

    runTest("PWD: output ends with newline", [&]() {
        fs.setCurrentDirectory(ali);

        std::ostringstream output;
        Context context(fs, input, output);

        pwd.execute({}, context);

        const std::string result = output.str();

        check(!result.empty(), "Output is empty");
        check(result.back() == '\n', "Output does not end with newline");
    }, passed, failed);

    // ----------------------------------------
    // 5. Current directory changes
    // ----------------------------------------

    runTest("PWD: after changing current directory", [&]() {
        fs.setCurrentDirectory(ali);

        std::ostringstream firstOutput;
        Context firstContext(fs, input, firstOutput);

        pwd.execute({}, firstContext);

        check(
            firstOutput.str() == "/home/ali\n",
            "Incorrect output before changing directory"
        );

        fs.setCurrentDirectory(documents);

        std::ostringstream secondOutput;
        Context secondContext(fs, input, secondOutput);

        pwd.execute({}, secondContext);

        check(
            secondOutput.str() == "/home/ali/Documents\n",
            "PWD did not reflect the changed directory"
        );
    }, passed, failed);

    // ----------------------------------------
    // 6. One extra argument
    // ----------------------------------------

    runTest("PWD: one extra argument", [&]() {
        fs.setCurrentDirectory(ali);

        std::ostringstream output;
        Context context(fs, input, output);

        try {
            pwd.execute({"Documents"}, context);
        }
        catch (const std::runtime_error& e) {
            check(
                std::string(e.what()) == "pwd: too many arguments",
                "Incorrect exception message"
            );

            check(
                output.str().empty(),
                "Output should be empty after an error"
            );

            return;
        }

        throw std::runtime_error(
            "Expected runtime_error was not thrown"
        );
    }, passed, failed);

    // ----------------------------------------
    // 7. Multiple extra arguments
    // ----------------------------------------

    runTest("PWD: multiple extra arguments", [&]() {
        fs.setCurrentDirectory(ali);

        std::ostringstream output;
        Context context(fs, input, output);

        try {
            pwd.execute({"Documents", "notes.txt"}, context);
        }
        catch (const std::runtime_error& e) {
            check(
                std::string(e.what()) == "pwd: too many arguments",
                "Incorrect exception message"
            );

            check(
                output.str().empty(),
                "Output should be empty after an error"
            );

            return;
        }

        throw std::runtime_error(
            "Expected runtime_error was not thrown"
        );
    }, passed, failed);

    // ----------------------------------------
    // Summary
    // ----------------------------------------

    std::cout << "\n========== PWD COMMAND TESTS ==========\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';
    std::cout << "Total:  " << passed + failed << '\n';
    std::cout << "=======================================\n";

    return failed == 0 ? 0 : 1;
}
