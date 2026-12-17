#pragma once
#include "filesystem/PathResolver.hpp"
#include "filesystem/Directory.hpp"
#include <algorithm>
#include <memory>
#include <stdexcept>
#include <utility>
class FileSystem;

class wildcard {
public:
    static void expand(std::vector<std::string>& args,
                       const FileSystem& fs);
private:
    static bool hasWildcard(const std::string& text);
    static bool match(const std::string& pattern,
               const std::string& directoryName);
    static bool matchRecursive(const std::string& pattern,
               const std::string& directoryName,
               std::size_t p , std::size_t r);
};