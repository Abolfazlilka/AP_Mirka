#include "commands/MvCommand.hpp"
#include "core/Colors.hpp"

enum class OverwriteMode {
    Force,
    Interactive,
    NoClobber
};

void MvCommand::execute(const std::vector<std::string>& args, Context& context) {
    OverwriteMode overwriteMode = OverwriteMode::Force;
    bool verbose = false;

    std::vector<std::string> paths;

    for (const std::string& arg : args) {
        if (arg == "-f") {
            overwriteMode = OverwriteMode::Force;
        }
        else if (arg == "-i") {
            overwriteMode = OverwriteMode::Interactive;
        }
        else if (arg == "-n") {
            overwriteMode = OverwriteMode::NoClobber;
        }
        else if (arg == "-v") {
            verbose = true;
        }
        else {
            paths.push_back(arg);
        }
    }

    if (paths.empty()) {
        throw std::runtime_error("mv: missing file operand");
    }

    if (paths.size() == 1) {
        throw std::runtime_error("mv: missing destination file operand after '" + paths[0] + "'");
    }

    std::vector<std::string> sources(paths.begin(), paths.end() - 1);
    std::string destination = paths.back();

    if (destination.empty()) {
        throw std::runtime_error("mv: invalid destination");
    }

    PathResolver resolver(context.getFileSystem());
    std::shared_ptr<Node> destinationNode;

    try {
        destinationNode = resolver.resolve(destination);
    }
    catch (const std::runtime_error& e) {
        if (std::string(e.what()) == "Directory does not found") {
            // hichi :)
        }
        else if (std::string(e.what()) == "Not a directory") {
            if (sources.size() == 1) {
                throw std::runtime_error("mv: cannot move '" + sources[0] + "' to '" + destination + "': Not a directory");
            }

            throw std::runtime_error("mv: target '" + destination + "' is not a directory");
        }
        else {
            throw;
        }
    }

    std::shared_ptr<Directory> destinationDirectory = std::dynamic_pointer_cast<Directory>(destinationNode);

    if (sources.size() > 1 && !destinationDirectory) {
        throw std::runtime_error("mv: target '" + destination + "' is not a directory");
    }

    if (destination.back() == '/' && !destinationDirectory) {
        if (!destinationNode) {
            throw std::runtime_error("mv: cannot move '" + sources[0] + "' to '" + destination + "': No such file or directory");
        }

        throw std::runtime_error("mv: cannot move '" + sources[0] + "' to '" + destination + "': Not a directory");
    }

    for (const std::string& source : sources) {

        if (source.empty()) {
            throw std::runtime_error("mv: cannot stat '" + source + "': No such file or directory");
        }

        std::shared_ptr<Node> sourceNode;

        try {
            sourceNode = resolver.resolve(source);
        }
        catch (const std::runtime_error& e) {
            if (std::string(e.what()) == "Directory does not found") {
                throw std::runtime_error("mv: cannot stat '" + source + "': No such file or directory");
            }
            else if (std::string(e.what()) == "Not a directory") {
                throw std::runtime_error("mv: cannot stat '" + source + "': Not a directory");
            }
            else {
                throw;
            }
        }

        if (!sourceNode) {
            throw std::runtime_error("mv: cannot stat '" + source + "': No such file or directory");
        }

        std::string sourcePath = source;

        while (sourcePath.size() > 1 && sourcePath.back() == '/') {
            sourcePath.pop_back();
        }

        if (sourcePath == "." || sourcePath == ".." ||
            (sourcePath.size() >= 2 && sourcePath.substr(sourcePath.size() - 2) == "/.") ||
            (sourcePath.size() >= 3 && sourcePath.substr(sourcePath.size() - 3) == "/..")) {

            throw std::runtime_error("mv: cannot move '" + source + "' to '" + destination + "': Device or resource busy");
        }

        Directory* sourceParent = sourceNode->getParent(); // salam sotonam mirka ro dost dari?

        if (sourceParent == nullptr) {
            throw std::runtime_error("mv: cannot move '" + source + "' to '" + destination + "': Device or resource busy");
        }

        std::string sourceName = sourceParent->getChildName(sourceNode.get());

        std::shared_ptr<Directory> sourceDirectory = std::dynamic_pointer_cast<Directory>(sourceNode);

        if (source.back() == '/' && !sourceDirectory) {
            throw std::runtime_error("mv: cannot stat '" + source + "': Not a directory");
        }

        Directory* targetParent = nullptr;

        std::string targetName;
        std::string targetParentPath;

        std::shared_ptr<Directory> targetParentDirectory;

        if (destinationDirectory) {
            targetParent = destinationDirectory.get();
            targetName = sourceName;
        }
        else {
            std::size_t lastSlash = destination.find_last_of('/');

            if (lastSlash == std::string::npos) {
                targetParentPath = ".";
                targetName = destination;
            }
            else {
                targetName = destination.substr(lastSlash + 1);

                if (lastSlash == 0) {
                    targetParentPath = "/";
                }
                else {
                    targetParentPath = destination.substr(0, lastSlash);
                }
            }

            std::shared_ptr<Node> targetParentNode;

            try {
                targetParentNode = resolver.resolve(targetParentPath);
            }
            catch (const std::runtime_error& e) {
                if (std::string(e.what()) == "Directory does not found") {
                    throw std::runtime_error("mv: cannot move '" + source + "' to '" + destination + "': No such file or directory");
                }
                else if (std::string(e.what()) == "Not a directory") {
                    throw std::runtime_error("mv: cannot move '" + source + "' to '" + destination + "': Not a directory");
                }
                else {
                    throw;
                }
            }

            if (!targetParentNode) {
                throw std::runtime_error("mv: cannot move '" + source + "' to '" + destination + "': No such file or directory");
            }

            targetParentDirectory = std::dynamic_pointer_cast<Directory>(targetParentNode);

            if (targetParentDirectory == nullptr) {
                throw std::runtime_error("mv: cannot move '" + source + "' to '" + destination + "': Not a directory");
            }

            targetParent = targetParentDirectory.get();
        }

        if (targetName.empty()) {
            throw std::runtime_error("mv: invalid destination '" + destination + "'");
        }

        std::string finalPath = destination;

        if (destinationDirectory) {
            while (finalPath.size() > 1 && finalPath.back() == '/') {
                finalPath.pop_back();
            }

            if (finalPath.back() != '/') {
                finalPath += "/";
            }

            finalPath += targetName;
        }

        std::shared_ptr<Node> targetNode;

        try {
            targetNode = targetParent->findChild(targetName);
        }
        catch (const std::runtime_error& e) {
            if (std::string(e.what()) == "Directory does not found") {
                // hichi :)
            }
            else {
                throw;
            }
        }

        if (targetNode && sourceNode == targetNode) {
            throw std::runtime_error("mv: '" + source + "' and '" + finalPath + "' are the same file");
        }

        if (sourceDirectory) {
            Directory* current = targetParent;

            while (current != nullptr) {
                if (current == sourceDirectory.get()) {
                    throw std::runtime_error("mv: cannot move '" + source + "' to a subdirectory of itself, '" + finalPath + "'");
                }

                current = current->getParent();
            }
        }

        if (targetNode != nullptr) {

            std::shared_ptr<Directory> targetDirectory = std::dynamic_pointer_cast<Directory>(targetNode);

            if (!sourceDirectory && targetDirectory) {
                throw std::runtime_error("mv: cannot overwrite directory '" + finalPath + "' with non-directory");
            }

            if (sourceDirectory && !targetDirectory) {
                throw std::runtime_error("mv: cannot overwrite non-directory '" + finalPath + "' with directory '" + source + "'");
            }

            if (sourceDirectory && targetDirectory) {
                throw std::runtime_error("mv: cannot move '" + source + "' to '" + finalPath + "': Directory not empty");
            }

            if (overwriteMode == OverwriteMode::NoClobber) {
                continue;
            }

            if (overwriteMode == OverwriteMode::Interactive) {
                context.getOutput() << context.color(Colors::YELLOW)
                    << "mv: overwrite '" << finalPath << "'? [Y/N] "
                    << context.color(Colors::RESET)
                    << std::flush;

                std::string answer;

                if (!std::getline(context.getInput(), answer)) {
                    continue;
                }

                if (answer.empty() || (answer[0] != 'y' && answer[0] != 'Y')) {
                    continue;
                }
            }
        }

        if (targetNode) {
            targetParent->removeChild(targetName);
        }

        try {
            sourceParent->removeChild(sourceName);
        }
        catch (...) {
            if (targetNode) {
                targetParent->addChild(targetName, targetNode);
            }

            throw;
        }

        try {
            targetParent->addChild(targetName, sourceNode);
        }
        catch (...) {
            sourceParent->addChild(sourceName, sourceNode);

            if (targetNode) {
                targetParent->addChild(targetName, targetNode);
            }

            throw;
        }

        if (verbose) {
            context.getOutput() << context.color(Colors::GREEN)
                                << "renamed '" << source
                                << "' -> '" << finalPath << "'"
                                << context.color(Colors::RESET)
                                << '\n';
        }
    }
}

std::string MvCommand::getDescription() const {
    return "Move or rename files and directories.";
}