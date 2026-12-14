#ifndef FILESYSTEM_HPP
#define FILESYSTEM_HPP
#include "filesystem/Directory.hpp"
#include <memory>
#include <string>
#include <stdexcept>

class FileSystem {
public:
    FileSystem();
    const std::shared_ptr<Directory>& getRoot() const;
    const std::shared_ptr<Directory>& getCurrentDirectory() const;
    void setCurrentDirectory(const std::shared_ptr<Directory>& currentDirectory);
    std::string getCurrentPath() const;

private:
    std::shared_ptr<Directory> rootDirectory;
    std::shared_ptr<Directory> currentDirectory;

    void initialize();
};
#endif //FILESYSTEM_HPP
