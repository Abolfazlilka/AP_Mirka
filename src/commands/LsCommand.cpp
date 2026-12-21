#include "commands/LsCommand.hpp"
#include "filesystem/PathResolver.hpp"
#include "filesystem/File.hpp"
#include "filesystem/Directory.hpp"
#include <stdexcept>
#include <iomanip>
#include <ostream>
#include "core/Colors.hpp"

#include "core/context.hpp"

void LsCommand::execute(const std::vector<std::string> &args, Context &context) {
    bool long_format = false;
    bool show_all = false;

    bool options_finished = false;
    std::vector<std::string> paths;

    for (auto const& arg : args) {
        if (arg.size() > 1 and arg.at(0) == '-' and !options_finished) {
            std::string options = arg.substr(1);
            for (auto const& option : options) {
                if (option == 'a') {
                    show_all = true;
                }else if (option == 'l') {
                    long_format = true;
                }else {
                    throw std::runtime_error(std::string("ls: invalid option -- '") + option + "'");
                }
            }
        }else {
            paths.push_back(arg);
            options_finished = true;
        }
    }

    if (paths.empty()) {
        paths.push_back(".");
    }

    PathResolver resolver(context.getFileSystem());

    std::vector<std::pair<std::string, std::shared_ptr<File>>> files;
    std::vector<std::pair<std::string, std::shared_ptr<Directory>>> directories;

    for (auto const& path : paths) {
        std::shared_ptr<Node> node;

        try {
            node = resolver.resolve(path);
        }catch (const std::exception& e) {
            if (e.what() == std::string("Directory does not found")) {
                throw std::runtime_error("ls: cannot access '" + path + "': No such file or directory");
            }else if (e.what() == std::string("Not a directory")) {
                throw std::runtime_error("ls: cannot access '" + path + "': Not a directory");
            }else {
                throw;
            }
        }

        auto dir = std::dynamic_pointer_cast<Directory>(node);
        auto file = std::dynamic_pointer_cast<File>(node);

        if (dir != nullptr) {
            directories.emplace_back(path,dir);
        }else if (file != nullptr) {
            files.emplace_back(path,file);
        }else {
            throw std::runtime_error(std::string("ls: unsupported node type"));
        }
    }

    auto& out = context.getOutput();

    auto printEntry = [&](char type, std::size_t size, const std::string& name) {
        if (long_format) {
            out << type << ' ' << std::setw(6) << size << ' ';
        }

        if (type == 'd') {
            out << context.color(Colors::BOLD)
                << context.color(Colors::BLUE)
                << name
                << context.color(Colors::RESET);
        } else {
            out << name;
        }

        out << '\n';
    };

    bool printed_anything = false;

    for (const auto& [path, file] : files) {
        printEntry('-',file->getSize(),path);
        printed_anything = true;
    }

    for (const auto& [path, dict] : directories) {
        if (paths.size() > 1) {
            if (printed_anything) {
                out << "\n";
            }

            out << context.color(Colors::BOLD)
                << context.color(Colors::MAGENTA)
                << path << ":"
                << context.color(Colors::RESET)
                << '\n';

            printed_anything = true;
        }

        if (show_all) {
            printEntry('d', dict->getSize(), ".");
            printEntry('d', 4096, "..");
        }

        for (const auto& child : dict->getChild()) {
            if (!show_all && !child.empty() && child[0] == '.') {
                continue;
            }

            auto node = dict->findChild(child);
            auto file = std::dynamic_pointer_cast<File>(node);

            char type;

            if (file != nullptr) {
                type = '-';
            }else {
                type = 'd';
            }

            printEntry(type,node->getSize(),child);
        }
    }
}

std::string LsCommand::getDescription() const {
    return "List files and directory contents.";
}