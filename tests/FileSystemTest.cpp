#include "filesystem/FileSystem.hpp"
#include "filesystem/File.hpp"
#include "filesystem/Directory.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <functional>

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
        std::cout << "[FAIL] " << name << ": " << e.what() << '\n';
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

int main() {
    FileSystem fs;

    auto root = fs.getRoot();
    auto current = fs.getCurrentDirectory();

    int passed = 0;
    int failed = 0;

    // Test 1: Root exists
    runTest("Root directory exists", [&]() {
        check(root != nullptr, "Root is null");
    }, passed, failed);

    // Test 2: Initial directory
    runTest("Initial directory is /home/ali", [&]() {
        auto home = getDirectory(root, "home");
        auto ali = getDirectory(home, "ali");

        check(current == ali, "Current directory is not ali");
    }, passed, failed);

    // Test 3: Root size
    runTest("Root size is 4096", [&]() {
        check(root->getSize() == 4096, "Incorrect root size");
    }, passed, failed);

    // Test 4: Root children
    runTest("Root directories exist", [&]() {
        for (const auto& name : {
            "bin", "etc", "home", "root", "tmp", "usr", "var"
        }) {
            getDirectory(root, name);
        }
    }, passed, failed);

    // Test 5: Home users
    runTest("Home users exist", [&]() {
        auto home = getDirectory(root, "home");

        getDirectory(home, "ali");
        getDirectory(home, "milad");
        getDirectory(home, "reza");
    }, passed, failed);

    // Test 6: Ali directories
    runTest("Ali directories exist", [&]() {
        auto home = getDirectory(root, "home");
        auto ali = getDirectory(home, "ali");

        for (const auto& name : {
            "Desktop", "Documents", "Downloads", "Pictures", "lab"
        }) {
            getDirectory(ali, name);
        }
    }, passed, failed);

    // Test 7: Parent pointers
    runTest("Parent pointers are correct", [&]() {
        auto home = getDirectory(root, "home");
        auto ali = getDirectory(home, "ali");
        auto etc = getDirectory(root, "etc");

        check(home->getParent() == root.get(), "home parent is incorrect");
        check(ali->getParent() == home.get(), "ali parent is incorrect");
        check(etc->getParent() == root.get(), "etc parent is incorrect");
    }, passed, failed);

    // Test 8: ETC file contents
    runTest("ETC files have correct contents", [&]() {
        auto etc = getDirectory(root, "etc");

        check(
            getFile(etc, "passwd")->getContent() ==
            "root:x:0:0\nali:x:1000:1000\n",
            "Incorrect passwd content"
        );

        check(
            getFile(etc, "hosts")->getContent() ==
            "127.0.0.1 localhost\n",
            "Incorrect hosts content"
        );

        check(
            getFile(etc, "fstab")->getContent() ==
            "/dev/sda1 / ext4 defaults 0 1\n",
            "Incorrect fstab content"
        );
    }, passed, failed);

    // Test 9: File sizes
    runTest("ETC file sizes are correct", [&]() {
        auto etc = getDirectory(root, "etc");

        check(getFile(etc, "passwd")->getSize() == 27,
              "Incorrect passwd size");

        check(getFile(etc, "hosts")->getSize() == 20,
              "Incorrect hosts size");

        check(getFile(etc, "fstab")->getSize() == 30,
              "Incorrect fstab size");
    }, passed, failed);

    // Test 10: Ali files
    runTest("Ali files exist with correct contents", [&]() {
        auto home = getDirectory(root, "home");
        auto ali = getDirectory(home, "ali");

        check(
            getFile(ali, ".bashrc")->getContent() == "# bashrc\n",
            "Incorrect bashrc content"
        );

        auto documents = getDirectory(ali, "Documents");

        check(
            getFile(documents, "notes.txt")->getContent() ==
            "line 1\nline 2\nline 3\n",
            "Incorrect notes content"
        );

        check(
            getFile(documents, "students.csv")->getContent() ==
            "Name,Age,City\n"
            "Ali,20,Tehran\n"
            "Sara,22,Shiraz\n"
            "Amir,19,Tabriz\n",
            "Incorrect students.csv content"
        );

        check(
            getFile(documents, "main.cpp")->getContent() ==
            "int main() {\n"
            "    return 0;\n"
            "}\n",
            "Incorrect main.cpp content"
        );
    }, passed, failed);

    // Test 11: Documents file sizes
    runTest("Documents file sizes are correct", [&]() {
        auto home = getDirectory(root, "home");
        auto ali = getDirectory(home, "ali");
        auto documents = getDirectory(ali, "Documents");

        check(getFile(documents, "notes.txt")->getSize() == 21,
              "Incorrect notes size");

        check(getFile(documents, "students.csv")->getSize() == 58,
              "Incorrect students.csv size");

        check(getFile(documents, "main.cpp")->getSize() == 29,
              "Incorrect main.cpp size");
    }, passed, failed);

    // Test 12: Lab empty files
    runTest("Lab files exist and are empty", [&]() {
        auto home = getDirectory(root, "home");
        auto ali = getDirectory(home, "ali");
        auto lab = getDirectory(ali, "lab");

        for (const auto& name : {
            ".hidden", "Zed.txt", "a.txt", "ad12.py",
            "b.txt", "bg9x.py", "main.cpp", "name01.txt",
            "name02.py", "nameab.py", "notes.txt"
        }) {
            check(
                getFile(lab, name)->getContent().empty(),
                std::string(name) + " is not empty"
            );
        }

        auto src = getDirectory(lab, "src");

        check(
            getFile(src, "x.py")->getContent().empty(),
            "x.py is not empty"
        );
    }, passed, failed);

    // Summary
    std::cout << "\n========== TEST SUMMARY ==========\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';

    return failed == 0 ? 0 : 1;
}