#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

#include "filesystem/FileSystem.hpp"
#include "core/context.hpp"
#include "core/Banner.hpp"
#include "shell/shell.hpp"

int main(int argc, char* argv[]) {

#ifdef _WIN32

    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;

    if (GetConsoleMode(handle, &mode)) {
        SetConsoleMode(
            handle,
            mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING
        );
    }

#endif

    bool showBanner = true;
    bool enableColor = true;

    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];

        if (arg == "--no-banner") {
            showBanner = false;
        }
        else if (arg == "--color") {
            enableColor = false;
        }
    }

    FileSystem fs;

    Context context(fs, std::cin, std::cout);

    context.setBannerEnabled(showBanner);
    context.setColorEnabled(enableColor);

    Shell shell(context);

    if (context.isBannerEnabled()) {
        printBanner(context.getOutput(), context.isColorEnabled());
    }

    shell.run();

    return 0;
}