#include "commands/FileCommand.hpp"
#include "filesystem/PathResolver.hpp"
#include "filesystem/File.hpp"
#include "filesystem/Directory.hpp"
#include "core/context.hpp"
#include "core/Colors.hpp"

#include <stdexcept>
#include <ostream>

void FileCommand::execute(const std::vector<std::string> &args, Context &context) {
    if (args.empty()) {
        throw std::runtime_error("file: missing operand");
    }

    PathResolver resolver(context.getFileSystem());

    std::vector<std::pair<std::string, std::shared_ptr<Node>>> results;

    for (const auto& arg : args) {
        try {
            results.emplace_back(arg, resolver.resolve(arg));
        } catch (const std::exception& e) {
            if (e.what() == std::string("Directory does not found")) {
                throw std::runtime_error("file: cannot open '" + arg + "' (No such file or directory)");
            } else if (e.what() == std::string("Not a directory")) {
                throw std::runtime_error("file: cannot open '" + arg + "' (Not a directory)");
            } else {
                throw;
            }
        }
    }

    auto& out = context.getOutput();

    for (const auto& [name, node] : results) {
        auto dir = std::dynamic_pointer_cast<Directory>(node);
        auto file = std::dynamic_pointer_cast<File>(node);

        if (dir != nullptr) {
            out << context.color(Colors::BOLD) << context.color(Colors::BLUE) << name << context.color(Colors::RESET) << ": directory" << std::endl;

        }else if (file != nullptr) {

            out << context.color(Colors::CYAN) << name << context.color(Colors::RESET) << ": ";

            if (file->getSize() > 0) {
                auto slash = name.find_last_of('/');
                auto dot = name.find_last_of('.');

                if (dot != std::string::npos && (slash == std::string::npos || dot > slash)) {

                    auto extension = name.substr(dot);

                    if (extension == ".cpp" || extension == ".h") {
                        out << context.color(Colors::GREEN) << "C++ source, ASCII text"<< context.color(Colors::RESET) << std::endl;
                    } else {
                        out << "ASCII text" << std::endl;
                    }
                } else {
                    out << "ASCII text" << std::endl;
                }
            }else {
                out << context.color(Colors::YELLOW) << "empty" << context.color(Colors::RESET) << std::endl;
            }
        }
    }
}


std::string FileCommand::getDescription() const {
    return "Determine file types.";
}