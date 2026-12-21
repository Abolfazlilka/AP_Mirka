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
    bool bannerEnabled = false;
    bool colorEnabled = false;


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
    bool isBannerEnabled() const;
    void setBannerEnabled(bool enabled);
    bool isColorEnabled() const;
    void setColorEnabled(bool enabled);
    const char* color(const char* code) const;

};