#pragma once

#include <iostream>

class FileSystem;

class Context {
private:
    FileSystem& fs;
    std::istream& input;
    std::ostream& output;
    bool running = true;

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
};