#include "filesystem/Directory.hpp"
#include <stdexcept>
#include <utility>

std::size_t Directory::getSize() const {
    return 4096;
}

void Directory::addChild(const std::string &name, std::shared_ptr<Node> child) {
    auto res = this->children.try_emplace(name, std::move(child));

    if (!res.second) {
        throw std::runtime_error("Directory already exists");
    }
    else {
        res.first->second->setParent(this);
    }
}

std::shared_ptr<Node> Directory::removeChild(const std::string &name) {
    auto res = this->children.find(name);

    if (res != this->children.end()) {
        std::shared_ptr<Node> tempChild = res->second;
        tempChild->setParent(nullptr);
        this->children.erase(res);
        return tempChild;
    }
    else {
        throw std::runtime_error("Directory does not exist");
    }
}

std::shared_ptr<Node> Directory::findChild(const std::string &name) const {
    auto res = this->children.find(name);

    if (res != this->children.end()) {
        return res->second;
    }
    else {
        throw std::runtime_error("Directory does not found");
    }
}

std::shared_ptr<Node> Directory::findChildByAddress(const Node *address) const {
    for (auto it = this->children.begin(); it != this->children.end(); ++it) {
        if (it->second.get() == address) {
            return it->second;
        }
    }

    throw std::runtime_error("Child does not exist");
}

std::string Directory::getChildName(const Node* child) const {
    for (const auto& [name, node] : this->children) {
        if (node.get() == child) {
            return name;
        }
    }

    throw std::runtime_error("Child not found");
}


std::vector<std::string> Directory::getChild() const {
    std::vector<std::string> res;
    for (const auto& [name, node] : this->children) {
        res.push_back(name);
    }
    return res;
}