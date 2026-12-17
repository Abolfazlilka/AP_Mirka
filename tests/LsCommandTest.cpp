
#include "commands/LsCommand.hpp"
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

std::string runLs(
    LsCommand& ls,
    FileSystem& fs,
    std::istringstream& input,
    const std::vector<std::string>& args
) {
    std::ostringstream output;
    Context context(fs, input, output);

    ls.execute(args, context);

    return output.str();
}

// ----------------------------------------
// Main
// ----------------------------------------

int main() {
    FileSystem fs;
    LsCommand ls;

    std::istringstream input;

    int passed = 0;
    int failed = 0;

    auto root = fs.getRoot();
    auto home = getDirectory(root, "home");
    auto ali = getDirectory(home, "ali");
    auto documents = getDirectory(ali, "Documents");
    auto lab = getDirectory(ali, "lab");

    // ----------------------------------------
    // 1. Default listing
    // ----------------------------------------

    runTest("LS: default listing", [&]() {
        fs.setCurrentDirectory(ali);

        check(
            runLs(ls, fs, input, {}) ==
            "Desktop\n"
            "Documents\n"
            "Downloads\n"
            "Pictures\n"
            "lab\n",
            "Incorrect default listing"
        );
    }, passed, failed);

    // ----------------------------------------
    // 2. Show all entries
    // ----------------------------------------

    runTest("LS: show all entries (-a)", [&]() {
        fs.setCurrentDirectory(ali);

        check(
            runLs(ls, fs, input, {"-a"}) ==
            ".\n"
            "..\n"
            ".bashrc\n"
            "Desktop\n"
            "Documents\n"
            "Downloads\n"
            "Pictures\n"
            "lab\n",
            "Hidden entries or special entries are incorrect"
        );
    }, passed, failed);

    // ----------------------------------------
    // 3. Long format
    // ----------------------------------------

    runTest("LS: long format (-l)", [&]() {
        fs.setCurrentDirectory(ali);

        check(
            runLs(ls, fs, input, {"-l"}) ==
            "d   4096 Desktop\n"
            "d   4096 Documents\n"
            "d   4096 Downloads\n"
            "d   4096 Pictures\n"
            "d   4096 lab\n",
            "Incorrect long format output"
        );
    }, passed, failed);

    // ----------------------------------------
    // 4. Combined options (-la)
    // ----------------------------------------

    runTest("LS: combined options (-la)", [&]() {
        fs.setCurrentDirectory(ali);

        check(
            runLs(ls, fs, input, {"-la"}) ==
            "d   4096 .\n"
            "d   4096 ..\n"
            "-      9 .bashrc\n"
            "d   4096 Desktop\n"
            "d   4096 Documents\n"
            "d   4096 Downloads\n"
            "d   4096 Pictures\n"
            "d   4096 lab\n",
            "Incorrect combined options output"
        );
    }, passed, failed);

    // ----------------------------------------
    // 5. Reversed combined options (-al)
    // ----------------------------------------

    runTest("LS: reversed combined options (-al)", [&]() {
        fs.setCurrentDirectory(ali);

        check(
            runLs(ls, fs, input, {"-al"}) ==
            runLs(ls, fs, input, {"-la"}),
            "Option order should not affect output"
        );
    }, passed, failed);

    // ----------------------------------------
    // 6. Listing a specific file
    // ----------------------------------------

    runTest("LS: specific file", [&]() {
        fs.setCurrentDirectory(ali);

        check(
            runLs(ls, fs, input, {"Documents/notes.txt"}) ==
            "Documents/notes.txt\n",
            "Incorrect specific file output"
        );
    }, passed, failed);

    // ----------------------------------------
    // 7. Listing a specific file in long format
    // ----------------------------------------

    runTest("LS: specific file with long format", [&]() {
        fs.setCurrentDirectory(ali);

        check(
            runLs(ls, fs, input, {"-l", "Documents/notes.txt"}) ==
            "-     21 Documents/notes.txt\n",
            "Incorrect long format for specific file"
        );
    }, passed, failed);

    // ----------------------------------------
    // 8. Listing a directory
    // ----------------------------------------

    runTest("LS: specific directory", [&]() {
        fs.setCurrentDirectory(ali);

        check(
            runLs(ls, fs, input, {"lab"}) ==
            "Zed.txt\n"
            "a.txt\n"
            "ad12.py\n"
            "b.txt\n"
            "bg9x.py\n"
            "main.cpp\n"
            "name01.txt\n"
            "name02.py\n"
            "nameab.py\n"
            "notes.txt\n"
            "src\n",
            "Incorrect directory listing"
        );
    }, passed, failed);

    // ----------------------------------------
    // 9. Hidden entries in a specific directory
    // ----------------------------------------

    runTest("LS: hidden entries in directory", [&]() {
        fs.setCurrentDirectory(ali);

        check(
            runLs(ls, fs, input, {"-a", "lab"}) ==
            ".\n"
            "..\n"
            ".hidden\n"
            "Zed.txt\n"
            "a.txt\n"
            "ad12.py\n"
            "b.txt\n"
            "bg9x.py\n"
            "main.cpp\n"
            "name01.txt\n"
            "name02.py\n"
            "nameab.py\n"
            "notes.txt\n"
            "src\n",
            "Incorrect hidden entries in directory"
        );
    }, passed, failed);

    // ----------------------------------------
    // 10. Long format in a specific directory
    // ----------------------------------------

    runTest("LS: long format in directory", [&]() {
        fs.setCurrentDirectory(ali);

        check(
            runLs(ls, fs, input, {"-l", "lab"}) ==
            "-      0 Zed.txt\n"
            "-      0 a.txt\n"
            "-      0 ad12.py\n"
            "-      0 b.txt\n"
            "-      0 bg9x.py\n"
            "-      0 main.cpp\n"
            "-      0 name01.txt\n"
            "-      0 name02.py\n"
            "-      0 nameab.py\n"
            "-      0 notes.txt\n"
            "d   4096 src\n",
            "Incorrect long format directory listing"
        );
    }, passed, failed);

    // ----------------------------------------
    // 11. Long format with all entries
    // ----------------------------------------

    runTest("LS: long format with all entries", [&]() {
        fs.setCurrentDirectory(ali);

        check(
            runLs(ls, fs, input, {"-la", "lab"}) ==
            "d   4096 .\n"
            "d   4096 ..\n"
            "-      0 .hidden\n"
            "-      0 Zed.txt\n"
            "-      0 a.txt\n"
            "-      0 ad12.py\n"
            "-      0 b.txt\n"
            "-      0 bg9x.py\n"
            "-      0 main.cpp\n"
            "-      0 name01.txt\n"
            "-      0 name02.py\n"
            "-      0 nameab.py\n"
            "-      0 notes.txt\n"
            "d   4096 src\n",
            "Incorrect long format with all entries"
        );
    }, passed, failed);

    // ----------------------------------------
    // 12. Multiple paths: file and directory
    // ----------------------------------------

    runTest("LS: multiple paths - file and directory", [&]() {
        fs.setCurrentDirectory(ali);

        check(
            runLs(ls, fs, input, {"Documents/notes.txt", "lab"}) ==
            "Documents/notes.txt\n"
            "\n"
            "lab:\n"
            "Zed.txt\n"
            "a.txt\n"
            "ad12.py\n"
            "b.txt\n"
            "bg9x.py\n"
            "main.cpp\n"
            "name01.txt\n"
            "name02.py\n"
            "nameab.py\n"
            "notes.txt\n"
            "src\n",
            "Incorrect multiple paths output"
        );
    }, passed, failed);

    // ----------------------------------------
    // 13. Multiple paths in reversed order
    // ----------------------------------------

    runTest("LS: multiple paths - reversed input order", [&]() {
        fs.setCurrentDirectory(ali);

        check(
            runLs(ls, fs, input, {"lab", "Documents/notes.txt"}) ==
            runLs(ls, fs, input, {"Documents/notes.txt", "lab"}),
            "Files should be displayed before directories"
        );
    }, passed, failed);

    // ----------------------------------------
    // 14. Multiple directories
    // ----------------------------------------

    runTest("LS: multiple directories", [&]() {
        fs.setCurrentDirectory(ali);

        check(
            runLs(ls, fs, input, {"Documents", "lab"}) ==
            "Documents:\n"
            "main.cpp\n"
            "notes.txt\n"
            "students.csv\n"
            "\n"
            "lab:\n"
            "Zed.txt\n"
            "a.txt\n"
            "ad12.py\n"
            "b.txt\n"
            "bg9x.py\n"
            "main.cpp\n"
            "name01.txt\n"
            "name02.py\n"
            "nameab.py\n"
            "notes.txt\n"
            "src\n",
            "Incorrect multiple directories output"
        );
    }, passed, failed);

    // ----------------------------------------
    // 15. Nonexistent path
    // ----------------------------------------

    runTest("LS: nonexistent path", [&]() {
        fs.setCurrentDirectory(ali);

        std::ostringstream output;
        Context context(fs, input, output);

        try {
            ls.execute({"notfound"}, context);
        }
        catch (const std::runtime_error& e) {
            check(
                std::string(e.what()) ==
                "ls: cannot access 'notfound': No such file or directory",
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
    // 16. File used as an intermediate directory
    // ----------------------------------------

    runTest("LS: file is not a directory", [&]() {
        fs.setCurrentDirectory(ali);

        std::ostringstream output;
        Context context(fs, input, output);

        try {
            ls.execute({"Documents/notes.txt/anything"}, context);
        }
        catch (const std::runtime_error& e) {
            check(
                std::string(e.what()) ==
                "ls: cannot access 'Documents/notes.txt/anything': Not a directory",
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
    // 17. Multiple paths with one invalid path
    // ----------------------------------------

    runTest("LS: invalid path among multiple paths", [&]() {
        fs.setCurrentDirectory(ali);

        std::ostringstream output;
        Context context(fs, input, output);

        try {
            ls.execute({"Documents/notes.txt", "notfound", "lab"}, context);
        }
        catch (const std::runtime_error& e) {
            check(
                std::string(e.what()) ==
                "ls: cannot access 'notfound': No such file or directory",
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
    // 18. Invalid option
    // ----------------------------------------

    runTest("LS: invalid option", [&]() {
        fs.setCurrentDirectory(ali);

        std::ostringstream output;
        Context context(fs, input, output);

        try {
            ls.execute({"-x"}, context);
        }
        catch (const std::runtime_error& e) {
            check(
                std::string(e.what()) == "ls: invalid option -- 'x'",
                "Incorrect invalid option message"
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
    // 19. Empty directory
    // ----------------------------------------

    runTest("LS: empty directory", [&]() {
        fs.setCurrentDirectory(ali);

        auto emptyDirectory = std::make_shared<Directory>();
        ali->addChild("empty", emptyDirectory);

        check(
            runLs(ls, fs, input, {"empty"}).empty(),
            "Empty directory should produce no output"
        );

        check(
            runLs(ls, fs, input, {"-a", "empty"}) ==
            ".\n"
            "..\n",
            "Incorrect output for empty directory with -a"
        );
    }, passed, failed);

    // ----------------------------------------
    // 20. Output ends with newline
    // ----------------------------------------

    runTest("LS: output ends with newline", [&]() {
        fs.setCurrentDirectory(ali);

        const std::string result = runLs(ls, fs, input, {});

        check(!result.empty(), "Output is empty");
        check(result.back() == '\n', "Output does not end with newline");
    }, passed, failed);

    // ----------------------------------------
    // Summary
    // ----------------------------------------

    std::cout << "\n========== LS COMMAND TESTS ==========\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';
    std::cout << "Total:  " << passed + failed << '\n';
    std::cout << "======================================\n";

    return failed == 0 ? 0 : 1;
}
