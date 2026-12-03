#include "filesystem/File.hpp"

std::size_t File::getSize() const {
    return this->content.size();
}

const std::string& File::getContent() const {
    return this->content;
}
