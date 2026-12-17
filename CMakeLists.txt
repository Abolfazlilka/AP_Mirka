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

        include/commands/command.hpp
        src/commands/command.cpp

        include/core/context.hpp
        src/core/context.cpp
        src/commands/PwdCommand.cpp
        src/commands/CdCommand.cpp
        src/commands/LsCommand.cpp
)

add_executable(test
        tests/LsCommandTest.cpp
        src/filesystem/Node.cpp
        src/filesystem/File.cpp
        src/filesystem/Directory.cpp
        src/filesystem/FileSystem.cpp
        src/filesystem/PathResolver.cpp
        src/commands/PwdCommand.cpp
        src/commands/CdCommand.cpp
        src/core/context.cpp
        src/commands/LsCommand.cpp
)

target_include_directories(linux_simulator PRIVATE include)
target_include_directories(test PRIVATE include)