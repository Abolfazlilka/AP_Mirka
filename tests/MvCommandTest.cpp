#include "commands/MvCommand.hpp"
#include "core/context.hpp"
#include "filesystem/PathResolver.hpp"
#include "filesystem/File.hpp"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace {
void require(bool ok, const std::string& message) {
    if (!ok) throw std::runtime_error(message);
}
struct Fixture {
    FileSystem fs;
    std::istringstream input;
    std::ostringstream output;
    Context context;
    MvCommand command;
    std::shared_ptr<File> a = std::make_shared<File>();
    std::shared_ptr<File> b = std::make_shared<File>();
    std::shared_ptr<Directory> dir = std::make_shared<Directory>();
    std::shared_ptr<Directory> sub = std::make_shared<Directory>();
    explicit Fixture(const std::string& text = "") : input(text), context(fs, input, output) {
        a->setContent("alpha\n"); b->setContent("beta\n");
        auto cwd = fs.getCurrentDirectory();
        cwd->addChild("mv_a.txt", a); cwd->addChild("mv_b.txt", b);
        cwd->addChild("mv_dir", dir); dir->addChild("sub", sub);
    }
    void run(const std::vector<std::string>& args) { command.execute(args, context); }
    std::shared_ptr<Node> node(const std::string& path) { return PathResolver(fs).resolve(path); }
    bool missing(const std::string& path) {
        try { node(path); } catch (const std::runtime_error& e) {
            if (std::string(e.what()) == "Directory does not found") return true;
            throw;
        }
        return false;
    }
    void moved(const std::string& path, const std::shared_ptr<Node>& original, Directory* parent) {
        require(node(path) == original, "Node identity changed: " + path);
        require(original->getParent() == parent, "Wrong parent: " + path);
    }
    void unchanged() {
        moved("mv_a.txt", a, fs.getCurrentDirectory().get());
        moved("mv_b.txt", b, fs.getCurrentDirectory().get());
        moved("mv_dir", dir, fs.getCurrentDirectory().get());
        require(a->getContent() == "alpha\n" && b->getContent() == "beta\n", "Content changed");
    }
    void error(const std::vector<std::string>& args, const std::string& expected) {
        bool caught = false;
        try { run(args); } catch (const std::runtime_error& e) {
            caught = true; require(std::string(e.what()) == expected, std::string("Unexpected error: ") + e.what());
        }
        require(caught, "Expected exception");
    }
};
}
int main() {
    int passed = 0, failed = 0;
    auto test = [&](const std::string& name, const std::function<void()>& fn) {
        try { fn(); ++passed; std::cout << "[PASS] MV: " << name << '\n'; }
        catch (const std::exception& e) { ++failed; std::cout << "[FAIL] MV: " << name << "\n       " << e.what() << '\n'; }
    };
    test("rename file", [] { Fixture f; f.run({"mv_a.txt", "renamed.txt"}); f.moved("renamed.txt", f.a, f.fs.getCurrentDirectory().get()); require(f.missing("mv_a.txt") && f.a->getContent()=="alpha\n" && f.output.str().empty(), "Rename failed"); });
    test("move into directory", [] { Fixture f; f.run({"mv_a.txt", "mv_dir"}); f.moved("mv_dir/mv_a.txt", f.a, f.dir.get()); require(f.missing("mv_a.txt"), "Source remains"); });
    test("move and rename absolute", [] { Fixture f; f.run({"mv_a.txt", "/tmp/new.txt"}); f.moved("/tmp/new.txt", f.a, dynamic_cast<Directory*>(f.node("/tmp").get())); require(f.missing("mv_a.txt"), "Source remains"); });
    test("rename directory with descendants", [] { Fixture f; f.run({"mv_dir", "newdir"}); f.moved("newdir", f.dir, f.fs.getCurrentDirectory().get()); f.moved("newdir/sub", f.sub, f.dir.get()); require(f.missing("mv_dir"), "Source remains"); });
    test("move directory", [] { Fixture f; f.run({"mv_dir/", "/tmp/"}); f.moved("/tmp/mv_dir/sub", f.sub, f.dir.get()); f.moved("/tmp/mv_dir", f.dir, dynamic_cast<Directory*>(f.node("/tmp").get())); require(f.missing("mv_dir"), "Source remains"); });
    test("multiple sources", [] { Fixture f; f.run({"mv_a.txt", "mv_b.txt", "mv_dir"}); f.moved("mv_dir/mv_a.txt", f.a, f.dir.get()); f.moved("mv_dir/mv_b.txt", f.b, f.dir.get()); require(f.missing("mv_a.txt") && f.missing("mv_b.txt"), "Source remains"); });
    for (const std::vector<std::string>& flags : std::vector<std::vector<std::string>>{{}, {"-f"}, {"-n", "-f"}, {"-i", "-f"}}) {
        std::string label = "overwrite"; for (auto& flag : flags) label += " " + flag;
        test(label, [=] { Fixture f("sentinel\n"); auto args=flags; args.insert(args.end(), {"mv_a.txt", "mv_b.txt"}); f.run(args); f.moved("mv_b.txt", f.a, f.fs.getCurrentDirectory().get()); require(f.missing("mv_a.txt") && f.b->getParent()==nullptr && f.input.peek()=='s' && f.output.str().empty(), "Overwrite failed"); });
    }
    for (const std::string answer : {"y", "Y", "yes", "Yes", "n", "", "no"}) {
        test("interactive answer ["+answer+"]", [=] { Fixture f(answer+"\nnext\n"); f.run({"-i", "mv_a.txt", "mv_b.txt"}); bool yes=!answer.empty() && (answer[0]=='y'||answer[0]=='Y'); if (yes) { require(f.node("mv_b.txt")==f.a && f.missing("mv_a.txt"), "Overwrite failed"); } else f.unchanged(); require(f.output.str()=="mv: overwrite 'mv_b.txt'? " && f.input.peek()=='n', "Wrong prompt or input consumption"); });
    }
    test("interactive EOF", [] { Fixture f; f.run({"-i", "mv_a.txt", "mv_b.txt"}); f.unchanged(); });
    test("no clobber and last flag wins", [] { Fixture f; f.run({"-f", "-n", "-v", "mv_a.txt", "mv_b.txt"}); f.unchanged(); require(f.output.str().empty(), "Unexpected output"); });
    test("no clobber continues with next source", [] { Fixture f; auto old=std::make_shared<File>(); f.dir->addChild("mv_a.txt", old); f.run({"-n", "mv_a.txt", "mv_b.txt", "mv_dir"}); require(f.node("mv_dir/mv_a.txt")==old && f.node("mv_a.txt")==f.a && f.missing("mv_b.txt"), "Skip failed"); f.moved("mv_dir/mv_b.txt", f.b, f.dir.get()); });
    test("interactive last flag wins and final path", [] { Fixture f("yes\n"); f.dir->addChild("mv_a.txt", std::make_shared<File>()); f.run({"-n", "-i", "mv_a.txt", "mv_dir//"}); f.moved("mv_dir/mv_a.txt", f.a, f.dir.get()); require(f.output.str()=="mv: overwrite 'mv_dir/mv_a.txt'? ", "Wrong prompt"); });
    test("verbose rename", [] { Fixture f; f.run({"-v", "mv_a.txt", "new.txt"}); require(f.output.str()=="renamed 'mv_a.txt' -> 'new.txt'\n", "Wrong output"); });
    test("verbose directory path", [] { Fixture f; f.run({"-v", "mv_a.txt", "mv_dir///"}); require(f.output.str()=="renamed 'mv_a.txt' -> 'mv_dir/mv_a.txt'\n", "Wrong output"); });
    auto invalid = [&](const std::string& name, std::vector<std::string> args, std::string expected) {
        test(name, [=] { Fixture f("sentinel\n"); f.error(args, expected); f.unchanged(); require(f.output.str().empty() && f.input.peek()=='s' && f.context.isRunning(), "Unexpected side effect"); });
    };
    invalid("missing operands", {}, "mv: missing file operand");
    invalid("missing destination", {"mv_a.txt"}, "mv: missing destination file operand after 'mv_a.txt'");
    invalid("missing source", {"missing", "new"}, "mv: cannot stat 'missing': No such file or directory");
    invalid("empty source", {"", "new"}, "mv: cannot stat '': No such file or directory");
    invalid("empty destination", {"mv_a.txt", ""}, "mv: invalid destination");
    invalid("missing parent", {"mv_a.txt", "missing/new"}, "mv: cannot move 'mv_a.txt' to 'missing/new': No such file or directory");
    invalid("file as parent", {"mv_a.txt", "mv_b.txt/new"}, "mv: cannot move 'mv_a.txt' to 'mv_b.txt/new': Not a directory");
    invalid("multiple sources non-directory", {"mv_a.txt", "mv_b.txt", "new"}, "mv: target 'new' is not a directory");
    invalid("same file", {"mv_a.txt", "./mv_a.txt"}, "mv: 'mv_a.txt' and './mv_a.txt' are the same file");
    invalid("same directory via parent", {"mv_dir", "."}, "mv: 'mv_dir' and './mv_dir' are the same file");
    for (const std::string path : {"/", ".", "..", "mv_dir/../", "mv_dir/./"}) invalid("protected source "+path, {path, "new"}, "mv: cannot move '"+path+"' to 'new': Device or resource busy");
    invalid("move into itself", {"mv_dir", "mv_dir"}, "mv: cannot move 'mv_dir' to a subdirectory of itself, 'mv_dir/mv_dir'");
    invalid("move into descendant", {"mv_dir", "mv_dir/sub/new"}, "mv: cannot move 'mv_dir' to a subdirectory of itself, 'mv_dir/sub/new'");
    invalid("directory over file", {"mv_dir", "mv_b.txt"}, "mv: cannot overwrite non-directory 'mv_b.txt' with directory 'mv_dir'");
    invalid("source trailing slash on file", {"mv_a.txt/", "new"}, "mv: cannot stat 'mv_a.txt/': Not a directory");
    invalid("destination trailing slash on file", {"mv_a.txt", "mv_b.txt/"}, "mv: cannot move 'mv_a.txt' to 'mv_b.txt/': Not a directory");
    invalid("missing destination trailing slash", {"mv_a.txt", "missing/"}, "mv: cannot move 'mv_a.txt' to 'missing/': No such file or directory");
    test("file over directory collision", [] { Fixture f; f.dir->addChild("mv_a.txt", std::make_shared<Directory>()); f.error({"mv_a.txt", "mv_dir"}, "mv: cannot overwrite directory 'mv_dir/mv_a.txt' with non-directory"); f.unchanged(); });
    test("directory over directory collision", [] { Fixture f; auto d=std::make_shared<Directory>(); f.fs.getCurrentDirectory()->addChild("other", d); d->addChild("mv_dir", std::make_shared<Directory>()); f.error({"mv_dir", "other"}, "mv: cannot move 'mv_dir' to 'other/mv_dir': Directory not empty"); f.unchanged(); });
    test("partial success before error", [] { Fixture f; f.error({"mv_a.txt", "missing", "mv_b.txt", "mv_dir"}, "mv: cannot stat 'missing': No such file or directory"); f.moved("mv_dir/mv_a.txt", f.a, f.dir.get()); require(f.missing("mv_a.txt") && f.node("mv_b.txt")==f.b, "Wrong partial result"); });
    std::cout << "\nPassed: " << passed << "\nFailed: " << failed << '\n';
    return failed ? 1 : 0;
}
