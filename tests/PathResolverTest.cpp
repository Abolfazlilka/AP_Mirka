
#include "filesystem/FileSystem.hpp"
#include "filesystem/Directory.hpp"
#include "filesystem/File.hpp"
#include "filesystem/PathResolver.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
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

std::shared_ptr<File> getFile(
    const std::shared_ptr<Directory>& parent,
    const std::string& name
) {
    auto node = parent->findChild(name);
    auto file = std::dynamic_pointer_cast<File>(node);

    check(file != nullptr, name + " is not a file");
    return file;
}

void checkResolved(
    PathResolver& resolver,
    const std::string& path,
    const std::shared_ptr<Node>& expected
) {
    auto result = resolver.resolve(path);

    check(result != nullptr, "Resolver returned nullptr");
    check(result == expected, "Resolved node is not the expected node");
}

void checkRuntimeError(
    PathResolver& resolver,
    const std::string& path
) {
    try {
        resolver.resolve(path);
    }
    catch (const std::runtime_error&) {
        return;
    }
    catch (const std::exception& e) {
        throw std::runtime_error(
            std::string("Wrong exception type: ") + e.what()
        );
    }

    throw std::runtime_error("Expected runtime_error was not thrown");
}

void checkInvalidArgument(
    PathResolver& resolver,
    const std::string& path
) {
    try {
        resolver.resolve(path);
    }
    catch (const std::invalid_argument&) {
        return;
    }
    catch (const std::exception& e) {
        throw std::runtime_error(
            std::string("Wrong exception type: ") + e.what()
        );
    }

    throw std::runtime_error(
        "Expected invalid_argument was not thrown"
    );
}

// ----------------------------------------
// Main
// ----------------------------------------

int main() {
    FileSystem fs;
    PathResolver resolver(fs);

    int passed = 0;
    int failed = 0;

    // Expected nodes

    auto root = fs.getRoot();

    auto home = getDirectory(root, "home");
    auto ali = getDirectory(home, "ali");
    auto milad = getDirectory(home, "milad");

    auto documents = getDirectory(ali, "Documents");
    auto lab = getDirectory(ali, "lab");
    auto src = getDirectory(lab, "src");

    auto etc = getDirectory(root, "etc");

    auto notes = getFile(documents, "notes.txt");
    auto hosts = getFile(etc, "hosts");
    auto xPy = getFile(src, "x.py");

    // ----------------------------------------
    // 1. Absolute paths
    // ----------------------------------------

    runTest("Absolute path: root", [&]() {
        checkResolved(resolver, "/", root);
    }, passed, failed);

    runTest("Absolute path: /home", [&]() {
        checkResolved(resolver, "/home", home);
    }, passed, failed);

    runTest("Absolute path: /home/ali", [&]() {
        checkResolved(resolver, "/home/ali", ali);
    }, passed, failed);

    runTest("Absolute path: /home/ali/Documents", [&]() {
        checkResolved(resolver, "/home/ali/Documents", documents);
    }, passed, failed);

    runTest("Absolute path: file", [&]() {
        checkResolved(resolver, "/etc/hosts", hosts);
    }, passed, failed);

    // ----------------------------------------
    // 2. Relative paths
    // Initial current directory is /home/ali
    // ----------------------------------------

    runTest("Relative path: Documents", [&]() {
        checkResolved(resolver, "Documents", documents);
    }, passed, failed);

    runTest("Relative path: Documents/notes.txt", [&]() {
        checkResolved(resolver, "Documents/notes.txt", notes);
    }, passed, failed);

    runTest("Relative path: lab/src/x.py", [&]() {
        checkResolved(resolver, "lab/src/x.py", xPy);
    }, passed, failed);

    // ----------------------------------------
    // 3. Current directory (.)
    // ----------------------------------------

    runTest("Current directory: .", [&]() {
        checkResolved(resolver, ".", ali);
    }, passed, failed);

    runTest("Current directory: ./Documents", [&]() {
        checkResolved(resolver, "./Documents", documents);
    }, passed, failed);

    // ----------------------------------------
    // 4. Parent directory (..)
    // ----------------------------------------

    runTest("Parent directory: ..", [&]() {
        checkResolved(resolver, "..", home);
    }, passed, failed);

    runTest("Parent directory: ../milad", [&]() {
        checkResolved(resolver, "../milad", milad);
    }, passed, failed);

    runTest("Parent directory: ../../", [&]() {
        checkResolved(resolver, "../../", root);
    }, passed, failed);

    runTest("Parent directory: ../../../", [&]() {
        checkResolved(resolver, "../../../", root);
    }, passed, failed);

    runTest("Parent directory: ../../etc/hosts", [&]() {
        checkResolved(resolver, "../../etc/hosts", hosts);
    }, passed, failed);

    // ----------------------------------------
    // 5. Home shortcut (~)
    // ----------------------------------------

    runTest("Home shortcut: ~", [&]() {
        checkResolved(resolver, "~", ali);
    }, passed, failed);

    runTest("Home shortcut: ~/Documents", [&]() {
        checkResolved(resolver, "~/Documents", documents);
    }, passed, failed);

    runTest("Home shortcut: ~/Documents/notes.txt", [&]() {
        checkResolved(resolver, "~/Documents/notes.txt", notes);
    }, passed, failed);

    runTest("Home shortcut: ~/lab/src/x.py", [&]() {
        checkResolved(resolver, "~/lab/src/x.py", xPy);
    }, passed, failed);

    runTest("Home shortcut: ~/../milad", [&]() {
        checkResolved(resolver, "~/../milad", milad);
    }, passed, failed);

    // ----------------------------------------
    // 6. Repeated and trailing slashes
    // ----------------------------------------

    runTest("Repeated slashes", [&]() {
        checkResolved(
            resolver,
            "//home///ali//Documents//notes.txt",
            notes
        );
    }, passed, failed);

    runTest("Trailing slash on directory", [&]() {
        checkResolved(resolver, "/home/ali/Documents/", documents);
    }, passed, failed);

    runTest("Trailing slash on file", [&]() {
        checkResolved(resolver, "/etc/hosts/", hosts);
    }, passed, failed);

    // ----------------------------------------
    // 7. File handling
    // ----------------------------------------

    runTest("File as final component", [&]() {
        checkResolved(resolver, "/etc/hosts", hosts);
    }, passed, failed);

    runTest("File cannot have a child", [&]() {
        checkRuntimeError(resolver, "/etc/hosts/anything");
    }, passed, failed);

    runTest("File cannot have multiple children", [&]() {
        checkRuntimeError(resolver, "/etc/hosts/anything/else");
    }, passed, failed);

    // ----------------------------------------
    // 8. Invalid paths
    // ----------------------------------------

    runTest("Empty path", [&]() {
        checkInvalidArgument(resolver, "");
    }, passed, failed);

    runTest("Non-existing absolute path", [&]() {
        checkRuntimeError(resolver, "/home/ali/not-found");
    }, passed, failed);

    runTest("Non-existing relative path", [&]() {
        checkRuntimeError(resolver, "not-found");
    }, passed, failed);

    runTest("Non-existing nested path", [&]() {
        checkRuntimeError(resolver, "Documents/not-found.txt");
    }, passed, failed);

    // ----------------------------------------
    // 9. Additional home shortcut tests
    // ----------------------------------------

    runTest("Home shortcut: ~ali is not expanded", [&]() {
        checkRuntimeError(resolver, "~ali");
    }, passed, failed);

    runTest("Home shortcut: repeated slashes", [&]() {
        checkResolved(resolver, "~//Documents", documents);
    }, passed, failed);

    // ----------------------------------------
    // 10. Current directory changes
    // ----------------------------------------

    runTest("Relative path after changing current directory", [&]() {
        fs.setCurrentDirectory(documents);

        checkResolved(resolver, "notes.txt", notes);

        fs.setCurrentDirectory(ali);
    }, passed, failed);

    runTest("Relative parent path after changing current directory", [&]() {
        fs.setCurrentDirectory(documents);

        checkResolved(resolver, "../lab/src/x.py", xPy);

        fs.setCurrentDirectory(ali);
    }, passed, failed);

    // ----------------------------------------
    // Summary
    // ----------------------------------------

    std::cout << "\n========== PATH RESOLVER TESTS ==========\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';
    std::cout << "Total:  " << passed + failed << '\n';
    std::cout << "=========================================\n";

    return failed == 0 ? 0 : 1;
}
