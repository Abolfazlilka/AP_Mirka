cmake_minimum_required(VERSION 3.16)

project(LinuxSimulator LANGUAGES CXX)

# ==================================================
# C++ Configuration
# ==================================================

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ==================================================
# File System Sources
# ==================================================

set(FILESYSTEM_SOURCES
        src/filesystem/Node.cpp
        src/filesystem/File.cpp
        src/filesystem/Directory.cpp
        src/filesystem/FileSystem.cpp
        src/filesystem/PathResolver.cpp
)

# ==================================================
# Core Sources
# ==================================================

set(CORE_SOURCES
        src/core/context.cpp
)

# ==================================================
# Shell Sources
# ==================================================

set(SHELL_SOURCES
        src/shell/tokenizer.cpp
        src/shell/shell.cpp
        src/shell/Wildcard.cpp
)

# ==================================================
# Command Sources
# ==================================================

set(COMMAND_SOURCES
        src/commands/PwdCommand.cpp
        src/commands/CdCommand.cpp
        src/commands/LsCommand.cpp
        src/commands/ExitCommand.cpp
        src/commands/NanoCommand.cpp
        src/commands/FileCommand.cpp
        src/commands/MvCommand.cpp
        src/commands/HelpCommand.cpp
        src/commands/ClearCommand.cpp
        src/commands/TreeCommand.cpp
        src/commands/HistoryCommand.cpp
)

# ==================================================
# Mirka Core Library
# ==================================================

add_library(mirka_core STATIC
        ${FILESYSTEM_SOURCES}
        ${CORE_SOURCES}
        ${SHELL_SOURCES}
        ${COMMAND_SOURCES}
)

target_include_directories(mirka_core PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# ==================================================
# Main Executable
# ==================================================

add_executable(linux_simulator
        src/main.cpp
)

target_link_libraries(linux_simulator PRIVATE mirka_core)

# ==================================================
# Testing Configuration
# ==================================================

include(CTest)

if(BUILD_TESTING)

    # Create and register a test executable

    function(add_mirka_test target source test_name)

        add_executable(${target} ${source})

        target_link_libraries(${target} PRIVATE mirka_core)

        add_test(
                NAME ${test_name}
                COMMAND ${target}
        )

    endfunction()

    # ==============================================
    # File System Tests
    # ==============================================

    add_mirka_test(
            path_resolver_test
            tests/PathResolverTest.cpp
            PathResolverTest
    )

    # ==============================================
    # Shell Tests
    # ==============================================

    add_mirka_test(
            wildcard_test
            tests/WildcardTest.cpp
            WildcardTest
    )

    # ==============================================
    # Command Tests
    # ==============================================

    add_mirka_test(
            ls_test
            tests/LsCommandTest.cpp
            LsCommandTest
    )

    add_mirka_test(
            exit_test
            tests/ExitCommandTest.cpp
            ExitCommandTest
    )

    add_mirka_test(
            nano_test
            tests/NanoCommandTest.cpp
            NanoCommandTest
    )

    add_mirka_test(
            file_test
            tests/FileCommandTest.cpp
            FileCommandTest
    )

    add_mirka_test(
            mv_test
            tests/MvCommandTest.cpp
            MvCommandTest
    )

    add_mirka_test(
            help_test
            tests/HelpCommandTest.cpp
            HelpCommandTest
    )

    add_mirka_test(
            clear_test
            tests/ClearCommandTest.cpp
            ClearCommandTest
    )

    add_mirka_test(
            tree_test
            tests/TreeCommandTest.cpp
            TreeCommandTest
    )


add_executable(history_test
        tests/HistoryCommandTest.cpp

        src/filesystem/Node.cpp
        src/filesystem/File.cpp
        src/filesystem/Directory.cpp
        src/filesystem/FileSystem.cpp
        src/filesystem/PathResolver.cpp

        src/shell/tokenizer.cpp
        src/shell/shell.cpp
        src/shell/Wildcard.cpp

        src/commands/command.cpp
        src/commands/PwdCommand.cpp
        src/commands/CdCommand.cpp
        src/commands/LsCommand.cpp
        src/commands/ExitCommand.cpp
        src/commands/NanoCommand.cpp
        src/commands/FileCommand.cpp
        src/commands/MvCommand.cpp
        src/commands/HelpCommand.cpp
        src/commands/ClearCommand.cpp
        src/commands/TreeCommand.cpp
        src/commands/HistoryCommand.cpp

        src/core/context.cpp
)

target_include_directories(history_test PRIVATE include)

endif()

