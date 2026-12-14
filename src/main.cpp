#include <iostream>
#include <memory>
#include "filesystem/FileSystem.hpp"

int main() {
    FileSystem fs;

    // Test 1: Initial directory
    std::cout << "Test 1: " << fs.getCurrentPath() << '\n';

    // Test 2: Root directory
    fs.setCurrentDirectory(fs.getRoot());
    std::cout << "Test 2: " << fs.getCurrentPath() << '\n';

    // Test 3: /home
    auto home = std::dynamic_pointer_cast<Directory>(
        fs.getRoot()->findChild("home")
    );

    fs.setCurrentDirectory(home);
    std::cout << "Test 3: " << fs.getCurrentPath() << '\n';

    // Test 4: Nested directory
    auto ali = std::dynamic_pointer_cast<Directory>(
        home->findChild("ali")
    );

    auto documents = std::dynamic_pointer_cast<Directory>(
        ali->findChild("Documents")
    );

    fs.setCurrentDirectory(documents);
    std::cout << "Test 4: " << fs.getCurrentPath() << '\n';

    return 0;
}