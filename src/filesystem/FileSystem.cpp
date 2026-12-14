#include "filesystem/FileSystem.hpp"
#include "filesystem/File.hpp"

const std::shared_ptr<Directory>& FileSystem::getRoot() const {
    return this->rootDirectory;
}
const std::shared_ptr<Directory>& FileSystem::getCurrentDirectory() const {
    return this->currentDirectory;
}

void FileSystem::setCurrentDirectory(const std::shared_ptr<Directory> &currentDirectory) {
    this->currentDirectory = currentDirectory;
}

FileSystem::FileSystem() {
    this->rootDirectory = std::make_shared<Directory>();
    this->currentDirectory = rootDirectory;

    initialize();
}

void FileSystem::initialize() {

    // Root directories
    auto bin = std::make_shared<Directory>();
    auto etc = std::make_shared<Directory>();
    auto home = std::make_shared<Directory>();
    auto root = std::make_shared<Directory>();
    auto tmp = std::make_shared<Directory>();
    auto usr = std::make_shared<Directory>();
    auto var = std::make_shared<Directory>();

    rootDirectory->addChild("bin", bin);
    rootDirectory->addChild("etc", etc);
    rootDirectory->addChild("home", home);
    rootDirectory->addChild("root", root);
    rootDirectory->addChild("tmp", tmp);
    rootDirectory->addChild("usr", usr);
    rootDirectory->addChild("var", var);

    // /home
    auto ali = std::make_shared<Directory>();
    auto milad = std::make_shared<Directory>();
    auto reza = std::make_shared<Directory>();

    home->addChild("ali", ali);
    home->addChild("milad", milad);
    home->addChild("reza", reza);

    // /home/ali
    ali->addChild("Desktop", std::make_shared<Directory>());
    ali->addChild("Documents", std::make_shared<Directory>());
    ali->addChild("Downloads", std::make_shared<Directory>());
    ali->addChild("Pictures", std::make_shared<Directory>());

    auto lab = std::make_shared<Directory>();
    ali->addChild("lab", lab);

    // /home/ali/lab
    lab->addChild("src", std::make_shared<Directory>());

    // /home/milad
    milad->addChild("Downloads", std::make_shared<Directory>());

    // /home/reza
    reza->addChild("Downloads", std::make_shared<Directory>());

    // /root
    root->addChild("Downloads", std::make_shared<Directory>());

    // /usr
    usr->addChild("bin", std::make_shared<Directory>());

    // /var
    var->addChild("log", std::make_shared<Directory>());





    // /etc files

    auto passwd = std::make_shared<File>();
    passwd->setContent(
        "root:x:0:0\n"
        "ali:x:1000:1000\n"
    );
    etc->addChild("passwd", passwd);

    auto hosts = std::make_shared<File>();
    hosts->setContent("127.0.0.1 localhost\n");
    etc->addChild("hosts", hosts);

    auto fstab = std::make_shared<File>();
    fstab->setContent("/dev/sda1 / ext4 defaults 0 1\n");
    etc->addChild("fstab", fstab);

    // /home/ali files
    auto bashrc = std::make_shared<File>();
    bashrc->setContent("# bashrc\n");
    ali->addChild(".bashrc", bashrc);

    // /home/ali/Documents files
    auto documents = std::dynamic_pointer_cast<Directory>(
    ali->findChild("Documents")
);
    auto notes = std::make_shared<File>();
    notes->setContent(
        "line 1\n"
        "line 2\n"
        "line 3\n"
    );
    documents->addChild("notes.txt", notes);



    auto students = std::make_shared<File>();
    students->setContent(
        "Name,Age,City\n"
        "Ali,20,Tehran\n"
        "Sara,22,Shiraz\n"
        "Amir,19,Tabriz\n"
    );
    documents->addChild("students.csv", students);

    auto mainCpp = std::make_shared<File>();
    mainCpp->setContent(
        "int main() {\n"
        "    return 0;\n"
        "}\n"
    );
    documents->addChild("main.cpp", mainCpp);



    // /home/ali/lab empty files

    auto addEmptyFile = [](const std::shared_ptr<Directory>& directory, const std::string& name) {
        directory->addChild(name, std::make_shared<File>());
    };

    addEmptyFile(lab, ".hidden");
    addEmptyFile(lab, "Zed.txt");
    addEmptyFile(lab, "a.txt");
    addEmptyFile(lab, "ad12.py");
    addEmptyFile(lab, "b.txt");
    addEmptyFile(lab, "bg9x.py");
    addEmptyFile(lab, "main.cpp");
    addEmptyFile(lab, "name01.txt");
    addEmptyFile(lab, "name02.py");
    addEmptyFile(lab, "nameab.py");
    addEmptyFile(lab, "notes.txt");

    // /home/ali/lab/src
    auto src = std::dynamic_pointer_cast<Directory>(
    lab->findChild("src")
);
    addEmptyFile(src, "x.py");



    // Set initial working directory
    this->currentDirectory = ali;
}
std::string FileSystem::getCurrentPath() const {
    std::string path;

    Directory* current = this->currentDirectory.get();

    while (current != this->rootDirectory.get()) {
        if (current == nullptr) {
            throw std::runtime_error("Invalid directory");
        }

        Directory* parent = current->getParent();

        if (parent == nullptr) {
            throw std::runtime_error("Invalid directory path");
        }

        path = "/" + parent->getChildName(current) + path;

        current = parent;
    }

    return path.empty() ? "/" : path;
}