#ifndef NODE_HPP
#define NODE_HPP

#include <cstddef>
#include <string>

class Directory;

class Node {
public:
    Node() :parent(nullptr){}
    virtual ~Node();

    virtual std::size_t getSize() const = 0;
    Directory* getParent();

    void setParent(Directory* parent);

private:
    Directory* parent;
};

#endif