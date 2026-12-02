cmake_minimum_required(VERSION 3.16)

project(LinuxSimulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(linux_simulator
        src/main.cpp
        include/shell/Tokenizer.hpp
        src/shell/tokenizer.cpp
)

target_include_directories(linux_simulator PRIVATE include)