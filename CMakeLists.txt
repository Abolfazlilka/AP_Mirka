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

        src/core/context.cpp
        src/commands/TreeCommand.cpp
        src/commands/HistoryCommand.cpp
)

target_include_directories(linux_simulator PRIVATE include)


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

target_include_directories(path_resolver_test PRIVATE include)


add_executable(ls_test
        tests/LsCommandTest.cpp

        src/filesystem/Node.cpp
        src/filesystem/File.cpp
        src/filesystem/Directory.cpp
        src/filesystem/FileSystem.cpp
        src/filesystem/PathResolver.cpp

        src/commands/command.cpp
        src/commands/LsCommand.cpp

        src/core/context.cpp
)

target_include_directories(ls_test PRIVATE include)


add_executable(wildcard_test
        tests/WildcardTest.cpp

        src/shell/Wildcard.cpp

        src/filesystem/Node.cpp
        src/filesystem/File.cpp
        src/filesystem/Directory.cpp
        src/filesystem/FileSystem.cpp
        src/filesystem/PathResolver.cpp
)

target_include_directories(wildcard_test PRIVATE include)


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

target_include_directories(exit_test PRIVATE include)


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
)

target_include_directories(nano_test PRIVATE include)


add_executable(file_test
        tests/FileCommandTest.cpp

        src/filesystem/Node.cpp
        src/filesystem/File.cpp
        src/filesystem/Directory.cpp
        src/filesystem/FileSystem.cpp
        src/filesystem/PathResolver.cpp

        src/commands/FileCommand.cpp
        src/commands/command.cpp

        src/core/context.cpp
)

target_include_directories(file_test PRIVATE include)


add_executable(mv_test
        tests/MvCommandTest.cpp

        src/commands/MvCommand.cpp
        src/commands/command.cpp

        src/core/context.cpp

        src/filesystem/Node.cpp
        src/filesystem/File.cpp
        src/filesystem/Directory.cpp
        src/filesystem/FileSystem.cpp
        src/filesystem/PathResolver.cpp
)

target_include_directories(mv_test PRIVATE include)


add_executable(help_test
        tests/HelpCommandTest.cpp

        src/commands/command.cpp
        src/commands/HelpCommand.cpp
        src/commands/PwdCommand.cpp

        src/core/context.cpp

        src/filesystem/Node.cpp
        src/filesystem/File.cpp
        src/filesystem/Directory.cpp
        src/filesystem/FileSystem.cpp
        src/filesystem/PathResolver.cpp
)

target_include_directories(help_test PRIVATE include)


add_executable(clear_test
        tests/ClearCommandTest.cpp

        src/commands/ClearCommand.cpp
        src/commands/command.cpp

        src/core/context.cpp

        src/filesystem/Node.cpp
        src/filesystem/File.cpp
        src/filesystem/Directory.cpp
        src/filesystem/FileSystem.cpp
        src/filesystem/PathResolver.cpp
)

target_include_directories(clear_test PRIVATE include)

add_executable(tree_test
        tests/TreeCommandTest.cpp

        src/commands/TreeCommand.cpp
        src/commands/command.cpp

        src/core/context.cpp

        src/filesystem/Node.cpp
        src/filesystem/File.cpp
        src/filesystem/Directory.cpp
        src/filesystem/FileSystem.cpp
        src/filesystem/PathResolver.cpp
)

target_include_directories(tree_test PRIVATE include)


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
