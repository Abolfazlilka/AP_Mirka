cmake_minimum_required(VERSION 3.16)

project(LinuxSimulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(linux_simulator
        src/main.cpp

        src/filesystem/Node.cpp
        src/filesystem/File.cpp
        src/filesystem/Directory.cpp
        src/filesystem/FileSystem.cpp
        src/filesystem/PathResolver.cpp

        src/shell/tokenizer.cpp
        include/shell/shell.hpp
        src/shell/shell.cpp
        include/shell/Wildcard.hpp
        src/shell/Wildcard.cpp

        include/commands/command.hpp
        src/commands/command.cpp

        include/core/context.hpp
        src/core/context.cpp
        src/commands/PwdCommand.cpp
        src/commands/CdCommand.cpp
        include/commands/ExitCommand.hpp
        src/commands/ExitCommand.cpp
        include/commands/NanoCommand.hpp
        src/commands/NanoCommand.cpp
)

add_executable(path_resolver_test
        tests/PathResolverTest.cpp
        src/filesystem/Node.cpp
        src/filesystem/File.cpp
        src/filesystem/Directory.cpp
        src/filesystem/FileSystem.cpp
        src/filesystem/PathResolver.cpp
        src/commands/PwdCommand.cpp
        src/commands/CdCommand.cpp
        src/core/context.cpp
)

add_executable(wildcard_test
        tests/WildcardTest.cpp
        src/shell/Wildcard.cpp
        src/filesystem/Node.cpp
        src/filesystem/File.cpp
        src/filesystem/Directory.cpp
        src/filesystem/FileSystem.cpp
        src/filesystem/PathResolver.cpp
)

add_executable(exit_test
        tests/ExitCommandTest.cpp

        src/commands/ExitCommand.cpp
        src/commands/command.cpp
        src/core/context.cpp

        src/filesystem/Node.cpp
        src/filesystem/File.cpp
        src/filesystem/Directory.cpp
        src/filesystem/FileSystem.cpp
        src/filesystem/PathResolver.cpp
)
add_executable(nano_test
        tests/NanoCommandTest.cpp

        src/commands/NanoCommand.cpp
        src/commands/command.cpp
        src/core/context.cpp

        src/filesystem/Node.cpp
        src/filesystem/File.cpp
        src/filesystem/Directory.cpp
        src/filesystem/FileSystem.cpp
        src/filesystem/PathResolver.cpp
        tests/NanoCommandTest.cpp
)

target_include_directories(nano_test PRIVATE include)

target_include_directories(exit_test PRIVATE include)

target_include_directories(linux_simulator PRIVATE include)
target_include_directories(path_resolver_test PRIVATE include)
target_include_directories(wildcard_test PRIVATE include)