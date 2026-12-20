#include "commands/ClearCommand.hpp"
#include "core/context.hpp"
#include "filesystem/PathResolver.hpp"
#include "filesystem/File.hpp"
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
const std::string sequence = "\033[2J\033[H";
void require(bool condition, const std::string& message) {
    if (!condition) throw std::runtime_error(message);
}
struct Fixture {
    FileSystem fs;
    std::istringstream input{"next command\n"};
    std::ostringstream output;
    Context context{fs, input, output};
    ClearCommand command;
    void run() { command.execute({}, context); }
};
}

int main() {
    int passed = 0, failed = 0;
    auto test = [&](const std::string& name, const std::function<void()>& fn) {
        try {
            fn(); ++passed;
            std::cout << "[PASS] CLEAR: " << name << '\n';
        } catch (const std::exception& e) {
            ++failed;
            std::cout << "[FAIL] CLEAR: " << name << "\n       " << e.what() << '\n';
        }
    };
    test("exact ANSI output", [] {
        Fixture f; f.run();
        require(f.output.str() == sequence, "Unexpected escape sequence or extra output");
    });
    test("repeated execution", [] {
        Fixture f; f.run(); f.run(); f.run();
        require(f.output.str() == sequence + sequence + sequence, "Incorrect repeated output");
    });
    test("preserves existing stream output", [] {
        Fixture f; f.output << "previous output\n"; f.run();
        require(f.output.str() == "previous output\n" + sequence, "Existing stream output changed");
    });
    test("does not consume input", [] {
        Fixture f; f.run(); std::string line; std::getline(f.input, line);
        require(line == "next command", "Input was consumed");
    });
    test("shell remains running", [] {
        Fixture f; f.run(); require(f.context.isRunning(), "Shell stopped");
    });
    test("preserves current directory", [] {
        Fixture f; auto dir = f.fs.getCurrentDirectory(); auto path = f.fs.getCurrentPath(); f.run();
        require(f.fs.getCurrentDirectory() == dir && f.fs.getCurrentPath() == path, "Current directory changed");
    });
    test("preserves file identity and content", [] {
        Fixture f; auto file = std::make_shared<File>(); file->setContent("keep me\n");
        f.fs.getCurrentDirectory()->addChild("clear_test.txt", file); f.run();
        require(PathResolver(f.fs).resolve("clear_test.txt") == file, "File identity changed");
        require(file->getContent() == "keep me\n", "File content changed");
    });
    std::cout << "\nPassed: " << passed << " | Failed: " << failed << '\n';
    return failed == 0 ? 0 : 1;
}
