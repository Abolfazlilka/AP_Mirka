#ifndef PATHRESOLVER_HPP
#define PATHRESOLVER_HPP

#include <string>
#include <vector>
#include "filesystem/FileSystem.hpp"

class PathResolver {
public:
    PathResolver(const FileSystem &fs) : fs(fs) {};
    std::shared_ptr<Node> resolve(const std::string& path) const;

private:
    const FileSystem& fs;


    std::vector<std::string> splitPath(const std::string& path) const {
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

};
#endif //PATHRESOLVER_HPP
