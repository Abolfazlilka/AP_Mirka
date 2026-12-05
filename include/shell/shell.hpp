#pragma once
#include <iostream>
#include <ostream>
class Shell {
private:
    std::istream& input;
    std::ostream& output;

public:
    Shell(std::istream& input, std::ostream& output);
    void run() const;
};