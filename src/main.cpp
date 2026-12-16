#include <iostream>

#include "filesystem/FileSystem.hpp"
#include "core/context.hpp"
#include "shell/shell.hpp"

int main() {
    FileSystem fs;

    Context context(fs, std::cin, std::cout);

    Shell shell(context);

    shell.run();

    return 0;
}