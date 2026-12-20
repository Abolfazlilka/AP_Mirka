#include "commands/CdCommand.hpp"
#include <stdexcept>
#include "core/context.hpp"
#include "filesystem/PathResolver.hpp"
#include "filesystem/Directory.hpp"


void CdCommand::execute(const std::vector<std::string>& args, Context& context) {
    std::string  target_path;
    PathResolver resolver(context.getFileSystem());
    if (args.size() > 1) {
        throw std::runtime_error("cd: too many arguments");
    }else if (args.empty()) {
        target_path = "/home/ali";
    }else {
        target_path = args[0];
    }

    std::shared_ptr<Node> target;
    try {
        target = resolver.resolve(target_path);
    }catch (const std::runtime_error& e) {
        if (e.what() == std::string("Not a directory")) {
            std::string s = "cd: " + target_path + ": Not a directory";
            throw std::runtime_error(s);
        }else if (e.what() == std::string("Directory does not found")) {
            std::string s = "cd: " + target_path + ": No such file or directory";
            throw std::runtime_error(s);
        }
        throw;
    }
    auto dir = std::dynamic_pointer_cast<Directory>(target);
    if (dir != nullptr) {
        context.getFileSystem().setCurrentDirectory(dir);
    }else {
        std::string s = "cd: " + target_path + ": Not a directory";
        throw std::runtime_error(s);
    }

}


std::string CdCommand::getDescription() const {
    return "Change the current working directory.";
}