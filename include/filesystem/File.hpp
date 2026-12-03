#ifndef FILE_HPP
#define FILE_HPP

#include "filesystem/Node.hpp"

class File : public Node {
public:
    std::size_t getSize() const override;
    const std::string& getContent() const;
    void setContent(std::string content) { this->content = content; }
private:
    std::string content;
};




#endif