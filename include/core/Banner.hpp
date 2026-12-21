#pragma once
#include <ostream>

inline void printBanner(std::ostream& output, bool colorEnabled) {

    auto color = [colorEnabled](const char* code) {
        return colorEnabled ? code : "";
    };

    output << "\n"
           << color("\033[38;2;34;211;238m")
           << "███╗   ███╗██╗██████╗ ██╗  ██╗ █████╗ \n"
           << color("\033[38;2;56;189;248m")
           << "████╗ ████║██║██╔══██╗██║ ██╔╝██╔══██╗\n"
           << color("\033[38;2;96;165;250m")
           << "██╔████╔██║██║██████╔╝█████╔╝ ███████║\n"
           << color("\033[38;2;129;140;248m")
           << "██║╚██╔╝██║██║██╔══██╗██╔═██╗ ██╔══██║\n"
           << color("\033[38;2;167;139;250m")
           << "██║ ╚═╝ ██║██║██║  ██║██║  ██║██║  ██║\n"
           << color("\033[38;2;192;132;252m")
           << "╚═╝     ╚═╝╚═╝╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝\n"
           << color("\033[0m")
           << "\n"
           << color("\033[38;2;148;163;184m")
           << "Welcome to Mirka Linux Simulator\n"
           << color("\033[0m")
           << "\n"
           << std::flush;
}