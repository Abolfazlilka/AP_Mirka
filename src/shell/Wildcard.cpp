#include "shell/Wildcard.hpp"

bool wildcard::hasWildcard(const std::string &text) {
    if (text.find_first_of("*?[") != std::string::npos) {
        return true;
    } else {
        return false;
    }
}

bool wildcard::match(const std::string &pattern, const std::string &directoryName) {
    return matchRecursive(pattern, directoryName, 0, 0);
}

bool wildcard::matchRecursive(const std::string &pattern, const std::string &directoryName, std::size_t p,std::size_t r) {
    if (pattern.length() == p) {
        if (directoryName.length() == r) {
            return true;
        } else {
            return false;
        }
    }

    if (pattern[p] == '[' && r < directoryName.length()) {
        std::size_t closingBracket = pattern.find(']', p + 1);
        if (closingBracket == std::string::npos) {
            if (directoryName[r] == '[') {
                return matchRecursive(pattern, directoryName, p + 1, r + 1);
            }
            return false;
        }
        bool negated = (p + 1 < closingBracket && pattern[p + 1] == '!');
        std::size_t start = p + 1;
        if (negated) {
            start = p + 2;
        }
        if (start >= closingBracket) {
            return false;
        }
        bool find = false;
        for (std::size_t i = start; i < closingBracket; i++) {
            if (pattern[i] == directoryName[r]) {
                find = true;
                break;
            }
        }
        if (negated != find) {
            return matchRecursive(pattern, directoryName, closingBracket + 1, r + 1);
        }

        return false;
    }
    if (pattern[p] == '*') {
        if (matchRecursive(pattern, directoryName, p + 1, r)) {
            return true;
        } else if (r < directoryName.length() && matchRecursive(pattern, directoryName, p, r + 1)) {
            return true;
        } else {
            return false;
        }
    }

    if (r < directoryName.length()) {
        if (pattern[p] == directoryName[r] || pattern[p] == '?') {
            return matchRecursive(pattern, directoryName, p + 1, r + 1);
        } else {
            return false;
        }
    } else {
        return false;
    }
}

void wildcard::expand(std::vector<std::string> &args, const FileSystem &fs) {
    std::vector<std::string> expandedArgs;
    PathResolver pResolver(fs);

    for (const auto &arg : args) {
        if (hasWildcard(arg)) {
            auto lastSlash = arg.find_last_of('/');
            std::string directoryPath;
            std::string pattern;

            if (lastSlash != std::string::npos) {
                pattern = arg.substr(lastSlash + 1);
                directoryPath = arg.substr(0, lastSlash + 1);
            } else {
                directoryPath = ".";
                pattern = arg;
            }
            if (hasWildcard(directoryPath)) {
                expandedArgs.push_back(arg);
                continue;
            }
            std::shared_ptr<Node> nodePath;

            try {
                nodePath = pResolver.resolve(directoryPath);
            } catch (const std::runtime_error &) {
                expandedArgs.push_back(arg);
                continue;
            }

            std::shared_ptr<Directory> directory = std::dynamic_pointer_cast<Directory>(nodePath);

            if (!directory) {
                expandedArgs.push_back(arg);
                continue;
            }

            std::vector<std::string> childDic = directory->getChild();
            std::vector<std::string> matches;

            for (const auto &child : childDic) {
                if (!child.empty() && !pattern.empty() &&
                    child[0] == '.' && pattern[0] != '.') {
                    continue;
                }

                if (match(pattern, child)) {
                    matches.push_back(child);
                }
            }

            if (matches.empty()) {
                expandedArgs.push_back(arg);
                continue;
            }

            std::sort(matches.begin(), matches.end());

            for (const auto &matchName : matches) {
                if (lastSlash == std::string::npos) {
                    expandedArgs.push_back(matchName);
                } else {
                    expandedArgs.push_back(directoryPath + matchName);
                }
            }

        } else {
            expandedArgs.push_back(arg);
        }
    }

    args = std::move(expandedArgs);
}