#include "filesystem/Node.hpp"

Node::~Node() {

}

Directory* Node::getParent() {
    return this->parent;
}

void Node::setParent(Directory* parent) {
    this->parent = parent;
}