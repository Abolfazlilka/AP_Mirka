
#include "commands/CdCommand.hpp"
#include "core/context.hpp"
#include "filesystem/FileSystem.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <functional>

int passed = 0;
int failed = 0;

void runTest(const std::string& testName, const std::function<void()>& test) {
    try {
        test();
        std::cout << "[PASS] " << testName << std::endl;
        passed++;
    } catch (const std::exception& e) {
        std::cout << "[FAIL] " << testName << " : " << e.what() << std::endl;
        failed++;
    }
}

void assertEqual(
    const std::string& actual,
    const std::string& expected,
    const std::string& message
) {
    if (actual != expected) {
        throw std::runtime_error(
            message + " | Expected: " + expected + " | Actual: " + actual
        );
    }
}

void assertThrows(
    const std::function<void()>& action,
    const std::string& expectedError
) {
    try {
        action();
    } catch (const std::exception& e) {
        assertEqual(e.what(), expectedError, "Unexpected exception");
        return;
    }

    throw std::runtime_error("Expected exception was not thrown");
}

int main() {
    CdCommand cd;

    // Test 1: No arguments should move to /home/ali
    runTest("CD: no arguments", [&]() {
        FileSystem fs;
        std::istringstream input;
        std::ostringstream output;
        Context context(fs, input, output);

        fs.setCurrentDirectory(fs.getRoot());

        cd.execute({}, context);

        assertEqual(
            fs.getCurrentPath(),
            "/home/ali",
            "Current directory should be /home/ali"
        );
    });

    // Test 2: Home shortcut
    runTest("CD: home shortcut", [&]() {
        FileSystem fs;
        std::istringstream input;
        std::ostringstream output;
        Context context(fs, input, output);

        fs.setCurrentDirectory(fs.getRoot());

        cd.execute({"~"}, context);

        assertEqual(
            fs.getCurrentPath(),
            "/home/ali",
            "Home shortcut should move to /home/ali"
        );
    });

    // Test 3: Absolute path
    runTest("CD: absolute path", [&]() {
        FileSystem fs;
        std::istringstream input;
        std::ostringstream output;
        Context context(fs, input, output);

        cd.execute({"/etc"}, context);

        assertEqual(
            fs.getCurrentPath(),
            "/etc",
            "Should move to /etc"
        );
    });

    // Test 4: Relative path
    runTest("CD: relative path", [&]() {
        FileSystem fs;
        std::istringstream input;
        std::ostringstream output;
        Context context(fs, input, output);

        cd.execute({"Documents"}, context);

        assertEqual(
            fs.getCurrentPath(),
            "/home/ali/Documents",
            "Should move to Documents"
        );
    });

    // Test 5: Current directory
    runTest("CD: current directory", [&]() {
        FileSystem fs;
        std::istringstream input;
        std::ostringstream output;
        Context context(fs, input, output);

        cd.execute({"."}, context);

        assertEqual(
            fs.getCurrentPath(),
            "/home/ali",
            "Current directory should remain unchanged"
        );
    });

    // Test 6: Parent directory
    runTest("CD: parent directory", [&]() {
        FileSystem fs;
        std::istringstream input;
        std::ostringstream output;
        Context context(fs, input, output);

        cd.execute({".."}, context);

        assertEqual(
            fs.getCurrentPath(),
            "/home",
            "Should move to parent directory"
        );
    });

    // Test 7: Parent of root should remain root
    runTest("CD: parent of root", [&]() {
        FileSystem fs;
        std::istringstream input;
        std::ostringstream output;
        Context context(fs, input, output);

        fs.setCurrentDirectory(fs.getRoot());

        cd.execute({".."}, context);

        assertEqual(
            fs.getCurrentPath(),
            "/",
            "Should remain at root"
        );
    });

    // Test 8: Combined relative path
    runTest("CD: combined relative path", [&]() {
        FileSystem fs;
        std::istringstream input;
        std::ostringstream output;
        Context context(fs, input, output);

        cd.execute({"Documents/../Desktop"}, context);

        assertEqual(
            fs.getCurrentPath(),
            "/home/ali/Desktop",
            "Should resolve combined relative path"
        );
    });

    // Test 9: Nonexistent path
    runTest("CD: nonexistent path", [&]() {
        FileSystem fs;
        std::istringstream input;
        std::ostringstream output;
        Context context(fs, input, output);

        const std::string oldPath = fs.getCurrentPath();

        assertThrows(
            [&]() {
                cd.execute({"missing"}, context);
            },
            "cd: missing: No such file or directory"
        );

        assertEqual(
            fs.getCurrentPath(),
            oldPath,
            "Current directory should not change after failure"
        );
    });

    // Test 10: File as destination
    runTest("CD: file as destination", [&]() {
        FileSystem fs;
        std::istringstream input;
        std::ostringstream output;
        Context context(fs, input, output);

        cd.execute({"Documents"}, context);

        assertThrows(
            [&]() {
                cd.execute({"notes.txt"}, context);
            },
            "cd: notes.txt: Not a directory"
        );

        assertEqual(
            fs.getCurrentPath(),
            "/home/ali/Documents",
            "Current directory should not change after failure"
        );
    });

    // Test 11: File in the middle of path
    runTest("CD: file in the middle of path", [&]() {
        FileSystem fs;
        std::istringstream input;
        std::ostringstream output;
        Context context(fs, input, output);

        const std::string oldPath = fs.getCurrentPath();

        assertThrows(
            [&]() {
                cd.execute(
                    {"/home/ali/Documents/notes.txt/test"},
                    context
                );
            },
            "cd: /home/ali/Documents/notes.txt/test: Not a directory"
        );

        assertEqual(
            fs.getCurrentPath(),
            oldPath,
            "Current directory should not change after failure"
        );
    });

    // Test 12: Too many arguments
    runTest("CD: too many arguments", [&]() {
        FileSystem fs;
        std::istringstream input;
        std::ostringstream output;
        Context context(fs, input, output);

        const std::string oldPath = fs.getCurrentPath();

        assertThrows(
            [&]() {
                cd.execute({"Documents", "Desktop"}, context);
            },
            "cd: too many arguments"
        );

        assertEqual(
            fs.getCurrentPath(),
            oldPath,
            "Current directory should not change after failure"
        );
    });

    std::cout << "\n========== CD COMMAND TESTS ==========\n";
    std::cout << "Passed: " << passed << std::endl;
    std::cout << "Failed: " << failed << std::endl;
    std::cout << "Total:  " << passed + failed << std::endl;
    std::cout << "======================================\n";

    return failed == 0 ? 0 : 1;
}
