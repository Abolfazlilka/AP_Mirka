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

const std::string sequence = "\033[2J\033[3J\033[H";

void require(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

struct Fixture {
    FileSystem fs;
    std::istringstream input{"next command\n"};
    std::ostringstream output;
    Context context{fs, input, output};
    ClearCommand command;

    Fixture() {
        context.setBannerEnabled(false);
        context.setColorEnabled(false);
    }

    void run() {
        command.execute({}, context);
    }
};

}

int main() {
    int passed = 0, failed = 0;

    auto test = [&](const std::string& name,
                    const std::function<void()>& fn) {
        try {
            fn();
            ++passed;
            std::cout << "[PASS] CLEAR: " << name << '\n';
        } catch (const std::exception& e) {
            ++failed;
            std::cout << "[FAIL] CLEAR: " << name
                      << "\n       " << e.what() << '\n';
        }
    };

    test("exact ANSI output", [] {
        Fixture f;
        f.run();

        require(
            f.output.str() == sequence,
            "Unexpected escape sequence or extra output"
        );
    });

    test("repeated execution", [] {
        Fixture f;

        f.run();
        f.run();
        f.run();

        require(
            f.output.str() == sequence + sequence + sequence,
            "Incorrect repeated output"
        );
    });

    test("preserves existing stream output", [] {
        Fixture f;

        f.output << "previous output\n";
        f.run();

        require(
            f.output.str() == "previous output\n" + sequence,
            "Existing stream output changed"
        );
    });

    test("does not consume input", [] {
        Fixture f;
        f.run();

        std::string line;
        std::getline(f.input, line);

        require(
            line == "next command",
            "Input was consumed"
        );
    });

    test("shell remains running", [] {
        Fixture f;
        f.run();

        require(
            f.context.isRunning(),
            "Shell stopped"
        );
    });

    test("preserves current directory", [] {
        Fixture f;

        auto dir = f.fs.getCurrentDirectory();
        auto path = f.fs.getCurrentPath();

        f.run();

        require(
            f.fs.getCurrentDirectory() == dir &&
            f.fs.getCurrentPath() == path,
            "Current directory changed"
        );
    });

    test("preserves file identity and content", [] {
        Fixture f;

        auto file = std::make_shared<File>();
        file->setContent("keep me\n");

        f.fs.getCurrentDirectory()->addChild(
            "clear_test.txt", file
        );

        f.run();

        require(
            PathResolver(f.fs).resolve("clear_test.txt") == file,
            "File identity changed"
        );

        require(
            file->getContent() == "keep me\n",
            "File content changed"
        );
    });

    test("banner enabled without colors", [] {
        Fixture f;

        f.context.setBannerEnabled(true);
        f.context.setColorEnabled(false);

        f.run();

        std::string result = f.output.str();

        require(
            result.find(sequence) == 0,
            "Clear sequence is missing"
        );

        require(
            result.find("Welcome to Mirka Linux Simulator")
                != std::string::npos,
            "Banner is missing"
        );

        require(
            result.substr(sequence.size()).find('\033')
                == std::string::npos,
            "Unexpected ANSI codes in plain banner"
        );
    });

    test("banner enabled with colors", [] {
        Fixture f;

        f.context.setBannerEnabled(true);
        f.context.setColorEnabled(true);

        f.run();

        std::string result = f.output.str();

        require(
            result.find(sequence) == 0,
            "Clear sequence is missing"
        );

        require(
            result.find("Welcome to Mirka Linux Simulator")
                != std::string::npos,
            "Banner is missing"
        );

        require(
            result.find("\033[38;2;") != std::string::npos,
            "Banner colors are missing"
        );

        require(
            result.find("\033[0m") != std::string::npos,
            "Color reset is missing"
        );
    });

    test("banner disabled with colors enabled", [] {
        Fixture f;

        f.context.setBannerEnabled(false);
        f.context.setColorEnabled(true);

        f.run();

        require(
            f.output.str() == sequence,
            "Unexpected banner or color output"
        );
    });

    test("repeated execution with banner", [] {
        Fixture f;

        f.context.setBannerEnabled(true);
        f.context.setColorEnabled(false);

        f.run();

        std::string firstOutput = f.output.str();

        require(
            firstOutput.find("Welcome to Mirka Linux Simulator")
                != std::string::npos,
            "Banner is missing"
        );

        f.run();

        require(
            f.output.str() == firstOutput + firstOutput,
            "Incorrect repeated banner output"
        );
    });

    test("preserves banner and color settings", [] {
        Fixture f;

        f.context.setBannerEnabled(true);
        f.context.setColorEnabled(true);

        f.run();

        require(
            f.context.isBannerEnabled(),
            "Banner setting changed"
        );

        require(
            f.context.isColorEnabled(),
            "Color setting changed"
        );
    });

    std::cout << "\nPassed: " << passed
              << " | Failed: " << failed << '\n';

    return failed == 0 ? 0 : 1;
}