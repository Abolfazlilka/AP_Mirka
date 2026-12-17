#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "shell/Wildcard.hpp"
#include "filesystem/FileSystem.hpp"
#include "filesystem/Directory.hpp"
#include "filesystem/File.hpp"

void checkExpansion(const FileSystem& fs,
                    std::vector<std::string> args,
                    const std::vector<std::string>& expected,
                    const std::string& testName) {
    wildcard::expand(args, fs);

    if (args != expected) {
        std::cerr << "Expected:";
        for (const auto& arg : expected) std::cerr << " [" << arg << "]";
        std::cerr << "\nActual:";
        for (const auto& arg : args) std::cerr << " [" << arg << "]";
        std::cerr << '\n';
        throw std::runtime_error("[FAIL] " + testName);
    }

    std::cout << "[PASS] " << testName << '\n';
}

int main() {
    try {
        FileSystem fs;
        auto dir = std::make_shared<Directory>();
        fs.getRoot()->addChild("wildcard_test", dir);
        fs.setCurrentDirectory(dir);

        for (const std::string name : {"b.txt", "a.txt", "c.txt", "main.cpp",
                                      "README", ".hidden.txt", "file[.log"}) {
            dir->addChild(name, std::make_shared<File>());
        }
        auto docs = std::make_shared<Directory>();
        dir->addChild("docs", docs);
        docs->addChild("note.txt", std::make_shared<File>());
        docs->addChild("report.txt", std::make_shared<File>());

        checkExpansion(fs, {"*"}, {"README", "a.txt", "b.txt", "c.txt", "docs", "file[.log", "main.cpp"}, "Star and sorting");
        checkExpansion(fs, {"*.txt"}, {"a.txt", "b.txt", "c.txt"}, "Extension and hidden file exclusion");
        checkExpansion(fs, {"*.*"}, {"a.txt", "b.txt", "c.txt", "file[.log", "main.cpp"}, "Star dot star");
        checkExpansion(fs, {"?.txt"}, {"a.txt", "b.txt", "c.txt"}, "Question mark");
        checkExpansion(fs, {"[ab].txt"}, {"a.txt", "b.txt"}, "Character set");
        checkExpansion(fs, {"[!ab].txt"}, {"c.txt"}, "Negated character set");
        checkExpansion(fs, {"m*?.[c]pp"}, {"main.cpp"}, "Combined wildcards");
        checkExpansion(fs, {"main*.cpp"}, {"main.cpp"}, "Star matches zero characters");
        checkExpansion(fs, {"file[.*"}, {"file[.log"}, "Unmatched opening bracket");
        checkExpansion(fs, {".*.txt"}, {".hidden.txt"}, "Explicit hidden file pattern");
        checkExpansion(fs, {"docs/*.txt"}, {"docs/note.txt", "docs/report.txt"}, "Relative directory path");
        checkExpansion(fs, {"./*.txt"}, {"./a.txt", "./b.txt", "./c.txt"}, "Current directory prefix");
        checkExpansion(fs, {"/wildcard_test/docs/*.txt"}, {"/wildcard_test/docs/note.txt", "/wildcard_test/docs/report.txt"}, "Absolute path");
        checkExpansion(fs, {"*.pdf"}, {"*.pdf"}, "No match preserves pattern");
        checkExpansion(fs, {"missing/*.txt"}, {"missing/*.txt"}, "Missing directory");
        checkExpansion(fs, {"README/*"}, {"README/*"}, "File is not a directory");
        checkExpansion(fs, {"doc*/*.txt"}, {"doc*/*.txt"}, "Wildcard in parent path remains unchanged");
        checkExpansion(fs, {"-l", "*.txt", "*.cpp", "*.pdf", "README"}, {"-l", "a.txt", "b.txt", "c.txt", "main.cpp", "*.pdf", "README"}, "Multiple arguments preserve order");
        checkExpansion(fs, {"README", ""}, {"README", ""}, "Ordinary and empty string arguments");
        checkExpansion(fs, {}, {}, "Empty argument vector");

        std::cout << "\nAll Wildcard tests passed!\n";
        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
