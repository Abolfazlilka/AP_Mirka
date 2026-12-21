
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>

#include "commands/TreeCommand.hpp"
#include "core/context.hpp"
#include "filesystem/FileSystem.hpp"
#include "filesystem/Directory.hpp"
#include "filesystem/File.hpp"

int main() {
    FileSystem fs;
    std::stringstream input;
    std::stringstream output;

    Context context(fs, input, output);
    TreeCommand tree;

    int passed = 0;
    int failed = 0;

    auto check = [&](bool condition, const std::string& name) {
        if (condition) {
            std::cout << "[PASS] TREE: " << name << "\n";
            ++passed;
        } else {
            std::cout << "[FAIL] TREE: " << name << "\n";
            ++failed;
        }
    };

    auto resetOutput = [&]() {
        output.str("");
        output.clear();
    };

    auto runTest = [&](
        const std::string& name,
        const std::vector<std::string>& args,
        const std::string& expected
    ) {
        resetOutput();

        try {
            tree.execute(args, context);

            std::string result = output.str();

            check(result == expected, name);

            if (result != expected) {
                std::cout << "Expected:\n" << expected;
                std::cout << "Actual:\n" << result;
            }

        } catch (const std::exception& error) {
            check(false, name);
            std::cout << "       " << error.what() << "\n";
        }
    };

    auto runErrorTest = [&](
        const std::string& name,
        const std::vector<std::string>& args,
        const std::string& expectedError
    ) {
        resetOutput();

        bool correctError = false;
        std::string actualError;

        try {
            tree.execute(args, context);
        } catch (const std::runtime_error& error) {
            actualError = error.what();
            correctError = actualError == expectedError;
        } catch (const std::exception& error) {
            actualError = error.what();
        }

        bool success = correctError && output.str().empty();

        check(success, name);

        if (!success) {
            std::cout << "Expected error: "
                      << expectedError << "\n";

            std::cout << "Actual error: "
                      << actualError << "\n";

            std::cout << "Actual output: "
                      << output.str() << "\n";
        }
    };

    // Test 1: Empty directory
    runTest(
        "empty directory",
        {"Desktop"},
        "Desktop\n"
    );

    // Test 2: Relative path
    runTest(
        "relative path",
        {"Documents"},
        "Documents\n"
        "├── main.cpp\n"
        "├── notes.txt\n"
        "└── students.csv\n"
    );

    // Test 3: Absolute path
    runTest(
        "absolute path",
        {"/etc"},
        "/etc\n"
        "├── fstab\n"
        "├── hosts\n"
        "└── passwd\n"
    );

    // Test 4: Nested directory
    runTest(
        "nested directory",
        {"lab/src"},
        "lab/src\n"
        "└── x.py\n"
    );

    // Expected lab directory structure
    const std::string labContent =
        "├── Zed.txt\n"
        "├── a.txt\n"
        "├── ad12.py\n"
        "├── b.txt\n"
        "├── bg9x.py\n"
        "├── main.cpp\n"
        "├── name01.txt\n"
        "├── name02.py\n"
        "├── nameab.py\n"
        "├── notes.txt\n"
        "└── src\n"
        "    └── x.py\n";

    // Test 5: Recursive tree
    runTest(
        "recursive tree",
        {"lab"},
        "lab\n" + labContent
    );

    // Test 6: No arguments
    const std::string currentContent =
        "├── Desktop\n"
        "├── Documents\n"
        "│   ├── main.cpp\n"
        "│   ├── notes.txt\n"
        "│   └── students.csv\n"
        "├── Downloads\n"
        "├── Pictures\n"
        "└── lab\n"
        "    ├── Zed.txt\n"
        "    ├── a.txt\n"
        "    ├── ad12.py\n"
        "    ├── b.txt\n"
        "    ├── bg9x.py\n"
        "    ├── main.cpp\n"
        "    ├── name01.txt\n"
        "    ├── name02.py\n"
        "    ├── nameab.py\n"
        "    ├── notes.txt\n"
        "    └── src\n"
        "        └── x.py\n";

    runTest(
        "current directory without arguments",
        {},
        ".\n" + currentContent
    );

    // Test 7: Explicit current directory
    runTest(
        "explicit current directory",
        {"."},
        ".\n" + currentContent
    );

    // Test 8: Parent directory
    runTest(
        "parent directory",
        {"../milad"},
        "../milad\n"
        "└── Downloads\n"
    );

    // Test 9: Hidden files
    resetOutput();

    try {
        tree.execute({"lab"}, context);

        check(
            output.str().find(".hidden") == std::string::npos,
            "hide hidden files"
        );

    } catch (const std::exception& error) {
        check(false, "hide hidden files");
        std::cout << "       " << error.what() << "\n";
    }

    // Create a custom directory for additional tests
    auto testDirectory = std::make_shared<Directory>();
    auto hiddenDirectory = std::make_shared<Directory>();
    auto visibleDirectory = std::make_shared<Directory>();

    hiddenDirectory->addChild(
        "secret.txt",
        std::make_shared<File>()
    );

    visibleDirectory->addChild(
        "child.txt",
        std::make_shared<File>()
    );

    testDirectory->addChild(
        "z.txt",
        std::make_shared<File>()
    );

    testDirectory->addChild(
        "a.txt",
        std::make_shared<File>()
    );

    testDirectory->addChild(
        ".hiddenDir",
        hiddenDirectory
    );

    testDirectory->addChild(
        "middle",
        visibleDirectory
    );

    fs.getCurrentDirectory()->addChild(
        "tree_test",
        testDirectory
    );

    // Test 10: Hidden directories and their contents
    resetOutput();

    try {
        tree.execute({"tree_test"}, context);

        std::string result = output.str();

        check(
            result.find(".hiddenDir") == std::string::npos &&
            result.find("secret.txt") == std::string::npos,
            "hide hidden directories and their contents"
        );

    } catch (const std::exception& error) {
        check(false, "hide hidden directories and their contents");
        std::cout << "       " << error.what() << "\n";
    }

    // Test 11: Alphabetical order and branch formatting
    runTest(
        "alphabetical order and branch formatting",
        {"tree_test"},
        "tree_test\n"
        "├── a.txt\n"
        "├── middle\n"
        "│   └── child.txt\n"
        "└── z.txt\n"
    );

    // Test 12: Directory containing only hidden nodes
    auto hiddenOnly = std::make_shared<Directory>();

    hiddenOnly->addChild(
        ".secret",
        std::make_shared<File>()
    );

    fs.getCurrentDirectory()->addChild(
        "hidden_only",
        hiddenOnly
    );

    runTest(
        "directory containing only hidden nodes",
        {"hidden_only"},
        "hidden_only\n"
    );

    // Test 13: Nonexistent path
    runErrorTest(
        "nonexistent path",
        {"unknown_directory"},
        "tree: unknown_directory: No such file or directory"
    );

    // Test 14: File instead of directory
    runErrorTest(
        "file instead of directory",
        {"Documents/main.cpp"},
        "tree: Documents/main.cpp: Not a directory"
    );

    // Test 15: File inside path
    runErrorTest(
        "file inside path",
        {"Documents/main.cpp/test"},
        "tree: Documents/main.cpp/test: Not a directory"
    );

    // Test 16: Extra arguments
    runErrorTest(
        "reject extra arguments",
        {"Documents", "Downloads"},
        "tree: too many arguments"
    );

    // Test 17: Preserve current working directory
    resetOutput();

    std::string previousPath = fs.getCurrentPath();
    auto previousDirectory = fs.getCurrentDirectory();

    try {
        tree.execute({"/etc"}, context);

        check(
            fs.getCurrentPath() == previousPath &&
            fs.getCurrentDirectory() == previousDirectory,
            "preserve current working directory"
        );

    } catch (const std::exception& error) {
        check(false, "preserve current working directory");
        std::cout << "       " << error.what() << "\n";
    }

    // Test 18: Command description
    check(
        tree.getDescription() ==
            "Display the directory structure as a tree.",
        "command description"
    );

    std::cout << "\nPassed: " << passed << "\n";
    std::cout << "Failed: " << failed << "\n";

    return failed == 0 ? 0 : 1;
}
