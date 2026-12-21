#include "filesystem/PathResolver.hpp"
#include <stdexcept>
#include <iterator>


std::vector<std::string> PathResolver::splitPath(const std::string& path) const {
    std::size_t co = 0;
    std::vector<std::string> v;

    while(true){

        auto p = path.substr(co, path.size()).find("/");

        if(p == std::string::npos) {
            if(path.substr(co, path.size()) !="") {
                v.push_back(path.substr(co, path.size()));
            }
            break;
        }

        if(path.substr(co, p) !=""){
            v.push_back(path.substr(co, p));
        }

        co = co + p + 1;
    }

    return v;
}
std::shared_ptr<Node> PathResolver::resolve(const std::string &path) const {
    std::shared_ptr<Node> current_node;
    std::string resolved_path = path;
    if (path == "") {
        throw std::invalid_argument("path is empty");
    } else {

        if (path[0] == '~' && (path.size() == 1 || path[1] == '/')) {
            resolved_path = "/home/ali" + path.substr(1);
        }
        if (resolved_path[0] == '/') {
            current_node = fs.getRoot();
        }else {
            current_node = fs.getCurrentDirectory();
        }
        auto v = splitPath(resolved_path);
        for (auto it = v.begin(); it != v.end(); ++it) {
            auto dir = std::dynamic_pointer_cast<Directory>(current_node);
            if (dir == nullptr) {
                //if (std::next(it) != v.end()) {
                    throw std::runtime_error("Not a directory");
               // }else {
               //     return current_node;
               // }

            }else {
                if (*it == "..") {
                    Directory* parent = dir->getParent();

                    if (parent != nullptr) {
                        Directory* grandparent = parent->getParent();

                        if (grandparent == nullptr) {
                            current_node = fs.getRoot();
                        } else {
                            current_node = grandparent->findChildByAddress(parent);
                        }
                    }
                }
                else if (*it == ".") {}
                else {
                    current_node = dir->findChild(*it);
                }
            }
        }
    }

    return current_node;

}
