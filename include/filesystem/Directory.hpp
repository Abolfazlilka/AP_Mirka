#ifndef DIRECTORY_HPP
#define DIRECTORY_HPP

#include <string>
#include <cstddef>
#include <map>
#include <memory>
#include <vector>

#include "filesystem/Node.hpp"

class Directory : public Node {
public:
    std::size_t getSize() const override;
    void addChild(const std::string& name, std::shared_ptr<Node> child);
    std::shared_ptr<Node> removeChild(const std::string& name);
    std::shared_ptr<Node> findChild(const std::string& name) const;
    std::shared_ptr<Node> findChildByAddress(const Node* address) const;
    std::string getChildName(const Node* child) const;
    std::vector<std::string> getChild() const;

private:
    std::map<std::string, std::shared_ptr<Node>> children;
};

#endif 