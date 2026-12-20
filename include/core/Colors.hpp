#pragma once

namespace Colors {
    inline constexpr char RESET[]   = "\033[0m";
    inline constexpr char BOLD[]    = "\033[1m";

    inline constexpr char RED[]     = "\033[38;2;253;164;175m";
    inline constexpr char GREEN[]   = "\033[38;2;134;239;172m";
    inline constexpr char YELLOW[]  = "\033[38;2;253;230;138m";
    inline constexpr char BLUE[]    = "\033[38;2;147;197;253m";
    inline constexpr char MAGENTA[] = "\033[38;2;196;181;253m";
    inline constexpr char CYAN[]    = "\033[38;2;103;232;249m";
    inline constexpr char WHITE[]   = "\033[38;2;203;213;225m";
    inline constexpr char GRAY[]    = "\033[38;2;148;163;184m";
}