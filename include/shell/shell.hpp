#pragma once
#include <istream>
#include <ostream>
#include <string>
#include <vector>

class Shell {
private:
    std::istream& input;
    std::ostream& output;

public:
    Shell(std::istream& input, std::ostream& output);
    void run() ;
};