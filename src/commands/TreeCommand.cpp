#include "commands/TreeCommand.hpp"
#include "core/context.hpp"
#include "core/Colors.hpp"
#include "filesystem/FileSystem.hpp"
#include <stdexcept>

#include "filesystem/PathResolver.hpp"

void TreeCommand::printTree(const std::shared_ptr<Directory> &directory,const std::string &prefix,std::ostream &out,Context &context) const {

    std::vector<std::string> s;

    for (const auto &entry: directory->getChild()) {
        if (entry[0] != '.') {
            s.push_back(entry);
        }
    }

    for (std::size_t i = 0; i < s.size(); ++i) {
        bool is_last = false;
        std::string new_prefix;

        if (i == s.size() - 1) {
            is_last = true;
        }

        auto node = directory->findChild(s[i]);
        auto dir = std::dynamic_pointer_cast<Directory>(node);

        if (is_last) {
            out << context.color(Colors::GRAY)
                << prefix << "└── "
                << context.color(Colors::RESET);

            new_prefix = prefix + "    ";
        } else {
            out << context.color(Colors::GRAY)
                << prefix << "├── "
                << context.color(Colors::RESET);

            new_prefix = prefix + "│   ";
        }

        if (dir != nullptr) {
            out << context.color(Colors::BOLD)
                << context.color(Colors::BLUE)
                << s[i]
                << context.color(Colors::RESET)
                << std::endl;
        } else {
            out << s[i] << std::endl;
        }

        if (dir != nullptr) {
            printTree(dir, new_prefix, out, context);
        }
    }
}


std::string TreeCommand::getDescription() const {
    return "Display the directory structure as a tree.";
}

void TreeCommand::execute(const std::vector<std::string> &args, Context &context) {
    std::string target_path;
    PathResolver resolver(context.getFileSystem());
    std::shared_ptr<Node> target_node;
    std::ostream &out = context.getOutput();

    if (args.size() > 1) {
        throw std::runtime_error("tree: too many arguments");
    } else if (args.empty()) {
        target_path = ".";
    } else {
        target_path = args[0];
    }

    std::shared_ptr<Directory> dir;

    try {
        target_node = resolver.resolve(target_path);
        dir = std::dynamic_pointer_cast<Directory>(target_node);
    } catch (const std::exception &e) {
        if (e.what() == std::string("Not a directory")) {
            throw std::runtime_error("tree: " + target_path + ": Not a directory");
        } else if (e.what() == std::string("Directory does not found")) {
            throw std::runtime_error("tree: " + target_path + ": No such file or directory");
        } else {
            throw;
        }
    }

    if (dir == nullptr) {
        throw std::runtime_error("tree: " + target_path + ": Not a directory");
    }

    out << context.color(Colors::BOLD)
        << context.color(Colors::MAGENTA)
        << target_path
        << context.color(Colors::RESET)
        << std::endl;

    printTree(dir, "", out, context);
}