#include "commands/FileCommand.hpp"
#include "core/context.hpp"
#include "filesystem/FileSystem.hpp"
#include "filesystem/Directory.hpp"
#include "filesystem/File.hpp"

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

std::string runFile(
    FileCommand& fileCommand,
    FileSystem& fs,
    std::istringstream& input,
    const std::vector<std::string>& args
) {
    std::ostringstream output;
    Context context(fs, input, output);

    fileCommand.execute(args, context);

    return output.str();
}

// ----------------------------------------
// Main
// ----------------------------------------

int main() {
    FileSystem fs;
    FileCommand fileCommand;

    std::istringstream input;

    int passed = 0;
    int failed = 0;

    auto root = fs.getRoot();
    auto home = getDirectory(root, "home");
    auto ali = getDirectory(home, "ali");

    fs.setCurrentDirectory(ali);

    // ----------------------------------------
    // 1. Directory type
    // ----------------------------------------

    runTest("FILE: directory type", [&]() {
        check(
            runFile(fileCommand, fs, input, {"Documents"}) ==
            "Documents: directory\n",
            "Incorrect directory type"
        );
    }, passed, failed);

    // ----------------------------------------
    // 2. C++ source file
    // ----------------------------------------

    runTest("FILE: C++ source file", [&]() {
        check(
            runFile(fileCommand, fs, input, {"Documents/main.cpp"}) ==
            "Documents/main.cpp: C++ source, ASCII text\n",
            "Incorrect C++ source file type"
        );
    }, passed, failed);

    // ----------------------------------------
    // 3. Header file
    // ----------------------------------------

    runTest("FILE: header file", [&]() {
        check(
            runFile(fileCommand, fs, input, {"Documents/main.h"}) ==
            "Documents/main.h: C++ source, ASCII text\n",
            "Incorrect header file type"
        );
    }, passed, failed);

    // ----------------------------------------
    // 4. Regular text file
    // ----------------------------------------

    runTest("FILE: regular text file", [&]() {
        check(
            runFile(fileCommand, fs, input, {"Documents/students.csv"}) ==
            "Documents/students.csv: ASCII text\n",
            "Incorrect regular text file type"
        );
    }, passed, failed);

    // ----------------------------------------
    // 5. Empty file
    // ----------------------------------------

    runTest("FILE: empty file", [&]() {
        check(
            runFile(fileCommand, fs, input, {"lab/a.txt"}) ==
            "lab/a.txt: empty\n",
            "Empty file should be recognized"
        );
    }, passed, failed);

    // ----------------------------------------
    // 6. Empty C++ source file
    // ----------------------------------------

    runTest("FILE: empty C++ file", [&]() {
        check(
            runFile(fileCommand, fs, input, {"lab/main.cpp"}) ==
            "lab/main.cpp: empty\n",
            "Empty file should be recognized before checking extension"
        );
    }, passed, failed);

    // ----------------------------------------
    // 7. Hidden file
    // ----------------------------------------

    runTest("FILE: hidden file", [&]() {
        check(
            runFile(fileCommand, fs, input, {".bashrc"}) ==
            ".bashrc: ASCII text\n",
            "Hidden file should be recognized as ASCII text"
        );
    }, passed, failed);

    // ----------------------------------------
    // 8. Multiple paths
    // ----------------------------------------

    runTest("FILE: multiple paths", [&]() {
        check(
            runFile(
                fileCommand,
                fs,
                input,
                {
                    "Documents",
                    "Documents/main.cpp",
                    "Documents/students.csv",
                    "lab/a.txt"
                }
            ) ==
            "Documents: directory\n"
            "Documents/main.cpp: C++ source, ASCII text\n"
            "Documents/students.csv: ASCII text\n"
            "lab/a.txt: empty\n",
            "Incorrect output for multiple paths"
        );
    }, passed, failed);

    // ----------------------------------------
    // 9. Nonexistent path
    // ----------------------------------------

    runTest("FILE: nonexistent path", [&]() {
        std::ostringstream output;
        Context context(fs, input, output);

        try {
            fileCommand.execute({"notfound.txt"}, context);
        }
        catch (const std::runtime_error& e) {
            check(
                std::string(e.what()) ==
                "file: cannot open 'notfound.txt' (No such file or directory)",
                "Incorrect error message"
            );

            check(
                output.str().empty(),
                "Output should be empty after an error"
            );

            return;
        }

        throw std::runtime_error("Expected runtime_error was not thrown");
    }, passed, failed);

    // ----------------------------------------
    // 10. File used as an intermediate directory
    // ----------------------------------------

    runTest("FILE: file is not a directory", [&]() {
        std::ostringstream output;
        Context context(fs, input, output);

        try {
            fileCommand.execute(
                {"Documents/notes.txt/anything"},
                context
            );
        }
        catch (const std::runtime_error& e) {
            check(
                std::string(e.what()) ==
                "file: cannot open 'Documents/notes.txt/anything' (Not a directory)",
                "Incorrect not-a-directory error message"
            );

            check(
                output.str().empty(),
                "Output should be empty after an error"
            );

            return;
        }

        throw std::runtime_error("Expected runtime_error was not thrown");
    }, passed, failed);

    // ----------------------------------------
    // 11. Multiple paths with one invalid path
    // ----------------------------------------

    runTest("FILE: invalid path among multiple paths", [&]() {
        std::ostringstream output;
        Context context(fs, input, output);

        try {
            fileCommand.execute(
                {"Documents/main.cpp", "notfound.txt", "Documents"},
                context
            );
        }
        catch (const std::runtime_error& e) {
            check(
                std::string(e.what()) ==
                "file: cannot open 'notfound.txt' (No such file or directory)",
                "Incorrect error message"
            );

            check(
                output.str().empty(),
                "Partial output should not be printed"
            );

            return;
        }

        throw std::runtime_error("Expected runtime_error was not thrown");
    }, passed, failed);

    // ----------------------------------------
    // 12. Missing operand
    // ----------------------------------------

    runTest("FILE: missing operand", [&]() {
        std::ostringstream output;
        Context context(fs, input, output);

        try {
            fileCommand.execute({}, context);
        }
        catch (const std::runtime_error& e) {
            check(
                std::string(e.what()) == "file: missing operand",
                "Incorrect missing operand error"
            );

            check(
                output.str().empty(),
                "Output should be empty after an error"
            );

            return;
        }

        throw std::runtime_error("Expected runtime_error was not thrown");
    }, passed, failed);

    // ----------------------------------------
    // 13. Output ends with newline
    // ----------------------------------------

    runTest("FILE: output ends with newline", [&]() {
        const std::string result =
            runFile(fileCommand, fs, input, {"Documents"});

        check(!result.empty(), "Output is empty");
        check(result.back() == '\n', "Output does not end with newline");
    }, passed, failed);

    // ----------------------------------------
    // Summary
    // ----------------------------------------

    std::cout << "\n========== FILE COMMAND TESTS ==========\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';
    std::cout << "Total:  " << passed + failed << '\n';
    std::cout << "========================================\n";

    return failed == 0 ? 0 : 1;
}