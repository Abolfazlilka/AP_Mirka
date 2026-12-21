#pragma once
#include <string>
#include <vector>
#include "filesystem/FileSystem.hpp"

class PathResolver {
public:
    PathResolver(const FileSystem &fs) : fs(fs) {};
    std::shared_ptr<Node> resolve(const std::string& path) const;

private:
    const FileSystem& fs;


    std::vector<std::string> splitPath(const std::string& path) const;

};
