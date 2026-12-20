#include "commands/NanoCommand.hpp"
#include "core/context.hpp"
#include "filesystem/PathResolver.hpp"
#include "filesystem/File.hpp"
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <memory>
#include <functional>
#include <vector>
#include <string>

namespace {
struct Fixture {
    FileSystem fs;
    std::istringstream input;
    std::ostringstream output;
    Context context;
    NanoCommand command;
    explicit Fixture(const std::string& text)
        : input(text), context(fs, input, output) {}
    void run(const std::vector<std::string>& args) { command.execute(args, context); }
    std::shared_ptr<File> file(const std::string& path) {
        auto result = std::dynamic_pointer_cast<File>(PathResolver(fs).resolve(path));
        if (!result) throw std::runtime_error("Expected a file: " + path);
        return result;
    }
    bool missing(const std::string& path) {
        try { PathResolver(fs).resolve(path); }
        catch (const std::runtime_error& e) {
            if (std::string(e.what()) == "Directory does not found") return true;
            throw;
        }
        return false;
    }
};
void require(bool ok, const std::string& message) {
    if (!ok) throw std::runtime_error(message);
}
void error(const std::vector<std::string>& args, const std::string& expected) {
    Fixture f("sentinel\n:wq\n");
    bool caught = false;
    try { f.run(args); }
    catch (const std::runtime_error& e) {
        caught = true;
        require(e.what() == expected, std::string("Unexpected error: ") + e.what());
    }
    require(caught, "Expected an exception");
    require(f.output.str().empty(), "Unexpected output");
    require(f.input.peek() == 's', "Invalid path consumed input");
    require(f.context.isRunning(), "Shell stopped");
}
}

int main() {
    int passed = 0, failed = 0;
    auto test = [&](const std::string& name, const std::function<void()>& fn) {
        try { fn(); ++passed; std::cout << "[PASS] " << name << '\n'; }
        catch (const std::exception& e) { ++failed; std::cout << "[FAIL] " << name << "\n       " << e.what() << '\n'; }
    };
    test("NANO: create and save", [] {
        Fixture f("Hello\nWorld\n:wq\nnext\n"); f.run({"new.txt"});
        require(f.file("new.txt")->getContent() == "Hello\nWorld\n", "Wrong content");
        require(f.output.str() == "[nano] saved 'new.txt' (12 bytes)\n", "Wrong save message");
        require(f.input.peek() == 'n' && f.context.isRunning(), "Did not return to shell");
    });
    test("NANO: append existing file", [] {
        Fixture f("extra\n:wq\n"); auto old = f.file("Documents/notes.txt")->getContent();
        f.run({"Documents/notes.txt"}); auto p = f.file("Documents/notes.txt");
        require(p->getContent() == old + "extra\n", "Wrong appended content");
        require(f.output.str() == "[nano] saved 'notes.txt' (" + std::to_string(p->getSize()) + " bytes)\n", "Wrong byte count");
    });
    for (bool eof : {false, true}) {
        test(eof ? "NANO: EOF new file" : "NANO: cancel new file", [=] {
            Fixture f(eof ? "discard\n" : "discard\n:q\n"); f.run({"new.txt"});
            require(f.missing("new.txt") && f.output.str().empty(), "Unexpected save");
        });
        test(eof ? "NANO: EOF existing file" : "NANO: cancel existing file", [=] {
            Fixture f(eof ? "discard\n" : "discard\n:q\n"); auto old = f.file("Documents/notes.txt")->getContent();
            f.run({"Documents/notes.txt"});
            require(f.file("Documents/notes.txt")->getContent() == old && f.output.str().empty(), "Existing file changed");
        });
    }
    test("NANO: empty file", [] { Fixture f(":wq\n"); f.run({"empty.txt"}); require(f.file("empty.txt")->getSize() == 0, "Not empty"); });
    test("NANO: blank lines and literal text", [] { Fixture f("\n:q extra\n:wq\n"); f.run({"new.txt"}); require(f.file("new.txt")->getContent() == "\n:q extra\n", "Wrong content"); });
    test("NANO: absolute path", [] { Fixture f("x\n:wq\n"); f.run({"/tmp/new.txt"}); require(f.file("/tmp/new.txt")->getContent() == "x\n", "Wrong destination"); });
    test("NANO: relative nested path", [] { Fixture f("x\n:wq\n"); f.run({"Documents/new.txt"}); require(f.file("Documents/new.txt")->getContent() == "x\n", "Wrong destination"); });
    test("NANO: missing operand", [] { error({}, "nano: missing file operand"); });
    test("NANO: too many arguments", [] { error({"a", "b"}, "nano: too many arguments"); });
    test("NANO: missing parent", [] { error({"missing/new.txt"}, "nano: missing/new.txt: No such file or directory"); });
    test("NANO: file as parent", [] { error({"Documents/notes.txt/new.txt"}, "nano: Documents/notes.txt/new.txt: Not a directory"); });
    test("NANO: intermediate file", [] { error({"Documents/notes.txt/sub/new.txt"}, "nano: Documents/notes.txt/sub/new.txt: Not a directory"); });
    for (const std::string path : {"Documents", ".", "..", "/", "Documents/"}) {
        test("NANO: directory " + path, [=] { error({path}, "nano: " + path + ": Is a directory"); });
    }
    test("NANO: trailing slash on file", [] { error({"Documents/notes.txt/"}, "nano: Documents/notes.txt/: Not a directory"); });
    test("NANO: missing trailing slash destination", [] { error({"missing/"}, "nano: missing/: No such file or directory"); });
    std::cout << "\nPassed: " << passed << "\nFailed: " << failed << '\n';
    return failed ? 1 : 0;
}
