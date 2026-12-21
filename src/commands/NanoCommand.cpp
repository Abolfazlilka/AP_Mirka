#include "commands/NanoCommand.hpp"
#include "core/Colors.hpp"

void NanoCommand::execute(const std::vector<std::string>& args,Context& context) {
    if (args.empty()) {
        throw std::runtime_error("nano: missing file operand");
    }
    if (args.size() > 1) {
        throw std::runtime_error("nano: too many arguments");
    }

    std::string filePath = args[0];
    std::size_t lastSlash = filePath.find_last_of('/');
    std::string parentPath;
    std::string fileName;

    if (lastSlash == std::string::npos) {
        parentPath = ".";
        fileName = filePath;
    }else if (lastSlash == 0) {
        parentPath = "/";
        fileName = filePath.substr(1);
    }else {
        parentPath = filePath.substr(0, lastSlash);
        fileName = filePath.substr(lastSlash + 1);
    }

    PathResolver resolver(context.getFileSystem());

    if (fileName.empty() || fileName == "." || fileName == "..") {
        std::shared_ptr<Node> targetNode;

        try {
            targetNode = resolver.resolve(filePath);
        }
        catch (const std::runtime_error& e) {
            std::string error = e.what();

            if (error == "Directory does not found") {
                throw std::runtime_error(
                    "nano: " + filePath + ": No such file or directory"
                );
            }

            if (error == "Not a directory") {
                throw std::runtime_error(
                    "nano: " + filePath + ": Not a directory"
                );
            }

            throw;
        }

        if (!targetNode) {
            throw std::runtime_error(
                "nano: " + filePath + ": No such file or directory"
            );
        }

        std::shared_ptr<Directory> targetDirectory =
            std::dynamic_pointer_cast<Directory>(targetNode);

        if (targetDirectory) {
            throw std::runtime_error(
                "nano: " + filePath + ": Is a directory"
            );
        }

        throw std::runtime_error(
            "nano: " + filePath + ": Not a directory"
        );
    }

    std::shared_ptr<Node> parentNode;

    try {
        parentNode = resolver.resolve(parentPath);
    }
    catch (const std::runtime_error& e) {
        std::string error = e.what();

        if (error == "Directory does not found") {
            throw std::runtime_error(
                "nano: " + filePath + ": No such file or directory"
            );
        }

        if (error == "Not a directory") {
            throw std::runtime_error(
                "nano: " + filePath + ": Not a directory"
            );
        }

        throw;
    }

    if (!parentNode) {
        throw std::runtime_error(
            "nano: " + filePath + ": No such file or directory"
        );
    }

    std::shared_ptr<Directory> parentDirectory =
        std::dynamic_pointer_cast<Directory>(parentNode);

    if (!parentDirectory) {
        throw std::runtime_error(
            "nano: " + filePath + ": Not a directory"
        );
    }

    std::shared_ptr<Node> akharintNode;

    try {
        akharintNode = parentDirectory->findChild(fileName);
    }
    catch (const std::runtime_error& e) {
        if (std::string(e.what()) != "Directory does not found") {
            throw;
        }
    }

    std::shared_ptr<File> file;

    if (akharintNode) {
        file = std::dynamic_pointer_cast<File>(akharintNode);

        if (!file) {
            throw std::runtime_error(
                "nano: " + filePath + ": Is a directory"
            );
        }
    }

    auto& input = context.getInput();

    std::string buffor;
    std::string line;

    bool save = false;

    while (std::getline(input, line)) {
        if (line == ":q") {
            return;
        }

        if (line == ":wq") {
            save = true;
            break;
        }

        buffor += line + '\n';
    }

    if (!save) {
        return;
    }

    if (file) {
        file->setContent(file->getContent() + buffor);
    }
    else {
        file = std::make_shared<File>();
        file->setContent(buffor);
        parentDirectory->addChild(fileName, file);
    }

    context.getOutput() << context.color(Colors::GREEN)
                    << "[nano] saved '" << fileName
                    << "' (" << file->getSize() << " bytes)"
                    << context.color(Colors::RESET)
                    << '\n';
}


std::string NanoCommand::getDescription() const {
    return "Create or append text to a file.";
}