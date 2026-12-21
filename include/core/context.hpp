#pragma once
#include <iostream>
#include "filesystem/FileSystem.hpp"
#include <vector>
#include <string>

class Context {
private:
    FileSystem& fs;
    std::istream& input;
    std::ostream& output;
    bool running = true;
    std::vector<std::string> history;

public:
    Context(
        FileSystem& fs,
        std::istream& input,
        std::ostream& output
    );
    FileSystem& getFileSystem();
    std::istream& getInput();
    std::ostream& getOutput();
    bool isRunning() const;
    void stop();

    const std::vector<std::string>& getHistory() const;

    void addHistory(const std::string& line);
};