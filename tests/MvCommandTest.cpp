#include "commands/MvCommand.hpp"
#include "core/context.hpp"
#include "filesystem/PathResolver.hpp"
#include "filesystem/Directory.hpp"
#include "filesystem/File.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace {

// Test utilities
void require(bool ok, const std::string& message) {
    if (!ok) {
        throw std::runtime_error(message);
    }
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

    explicit Fixture(const std::string& text = "")
        : input(text), context(fs, input, output) {

        context.setColorEnabled(false);
        context.setBannerEnabled(false);

        a->setContent("alpha\n");
        b->setContent("beta\n");

        auto cwd = fs.getCurrentDirectory();

        cwd->addChild("mv_a.txt", a);
        cwd->addChild("mv_b.txt", b);
        cwd->addChild("mv_dir", dir);
        dir->addChild("sub", sub);
    }

    void run(const std::vector<std::string>& args) {
        command.execute(args, context);
    }

    std::shared_ptr<Node> node(const std::string& path) {
        return PathResolver(fs).resolve(path);
    }

    bool missing(const std::string& path) {
        try {
            node(path);
        }
        catch (const std::runtime_error& e) {
            if (std::string(e.what()) == "Directory does not found") {
                return true;
            }

            throw;
        }

        return false;
    }

    void moved(
        const std::string& path,
        const std::shared_ptr<Node>& original,
        Directory* parent
    ) {
        require(node(path) == original, "Node identity changed: " + path);
        require(original->getParent() == parent, "Wrong parent: " + path);
    }

    void unchanged() {
        auto cwd = fs.getCurrentDirectory().get();

        moved("mv_a.txt", a, cwd);
        moved("mv_b.txt", b, cwd);
        moved("mv_dir", dir, cwd);

        require(
            a->getContent() == "alpha\n" &&
            b->getContent() == "beta\n",
            "Content changed"
        );
    }

    void expectOutput(const std::string& expected) {
        require(
            output.str() == expected,
            "Incorrect output.\n"
            "Expected: [" + expected + "]\n"
            "Actual:   [" + output.str() + "]"
        );
    }

    void error(
        const std::vector<std::string>& args,
        const std::string& expected
    ) {
        bool caught = false;

        try {
            run(args);
        }
        catch (const std::runtime_error& e) {
            caught = true;

            require(
                std::string(e.what()) == expected,
                "Incorrect error.\n"
                "Expected: [" + expected + "]\n"
                "Actual:   [" + std::string(e.what()) + "]"
            );
        }

        require(caught, "Expected exception was not thrown");
    }
};

}

// Main
int main() {
    int passed = 0;
    int failed = 0;

    auto test = [&](const std::string& name, const std::function<void()>& fn) {
        try {
            fn();
            ++passed;
            std::cout << "[PASS] MV: " << name << '\n';
        }
        catch (const std::exception& e) {
            ++failed;
            std::cout << "[FAIL] MV: " << name << '\n';
            std::cout << "       " << e.what() << '\n';
        }
    };

    // Basic operations
    test("rename file", [] {
        Fixture f;

        f.run({"mv_a.txt", "renamed.txt"});
        f.moved("renamed.txt", f.a, f.fs.getCurrentDirectory().get());

        require(f.missing("mv_a.txt"), "Source remains");
        require(f.a->getContent() == "alpha\n", "Content changed");

        f.expectOutput("");
    });

    test("move into directory", [] {
        Fixture f;

        f.run({"mv_a.txt", "mv_dir"});
        f.moved("mv_dir/mv_a.txt", f.a, f.dir.get());

        require(f.missing("mv_a.txt"), "Source remains");
    });

    test("move and rename absolute", [] {
        Fixture f;

        f.run({"mv_a.txt", "/tmp/new.txt"});

        f.moved(
            "/tmp/new.txt",
            f.a,
            dynamic_cast<Directory*>(f.node("/tmp").get())
        );

        require(f.missing("mv_a.txt"), "Source remains");
    });

    test("rename directory with descendants", [] {
        Fixture f;

        f.run({"mv_dir", "newdir"});

        f.moved("newdir", f.dir, f.fs.getCurrentDirectory().get());
        f.moved("newdir/sub", f.sub, f.dir.get());

        require(f.missing("mv_dir"), "Source remains");
    });

    test("move directory", [] {
        Fixture f;

        f.run({"mv_dir/", "/tmp/"});
        f.moved("/tmp/mv_dir/sub", f.sub, f.dir.get());

        f.moved(
            "/tmp/mv_dir",
            f.dir,
            dynamic_cast<Directory*>(f.node("/tmp").get())
        );

        require(f.missing("mv_dir"), "Source remains");
    });

    test("multiple sources", [] {
        Fixture f;

        f.run({"mv_a.txt", "mv_b.txt", "mv_dir"});

        f.moved("mv_dir/mv_a.txt", f.a, f.dir.get());
        f.moved("mv_dir/mv_b.txt", f.b, f.dir.get());

        require(
            f.missing("mv_a.txt") && f.missing("mv_b.txt"),
            "Source remains"
        );
    });

    // Overwrite modes
    const std::vector<std::vector<std::string>> overwriteFlags = {
        {},
        {"-f"},
        {"-n", "-f"},
        {"-i", "-f"}
    };

    for (const auto& flags : overwriteFlags) {
        std::string label = "overwrite";

        for (const auto& flag : flags) {
            label += " " + flag;
        }

        test(label, [=] {
            Fixture f("sentinel\n");

            auto args = flags;
            args.insert(args.end(), {"mv_a.txt", "mv_b.txt"});

            f.run(args);
            f.moved("mv_b.txt", f.a, f.fs.getCurrentDirectory().get());

            require(f.missing("mv_a.txt"), "Source remains");
            require(f.b->getParent() == nullptr, "Old destination remains");
            require(f.input.peek() == 's', "Unexpected input consumption");

            f.expectOutput("");
        });
    }

    // Interactive mode
    for (const std::string answer : {"y", "Y", "yes", "Yes", "n", "", "no"}) {
        test("interactive answer [" + answer + "]", [=] {
            Fixture f(answer + "\nnext\n");

            f.run({"-i", "mv_a.txt", "mv_b.txt"});

            bool yes = !answer.empty() &&
                       (answer[0] == 'y' || answer[0] == 'Y');

            if (yes) {
                f.moved("mv_b.txt", f.a, f.fs.getCurrentDirectory().get());

                require(f.missing("mv_a.txt"), "Source remains");
                require(f.b->getParent() == nullptr, "Old destination remains");
                require(f.a->getContent() == "alpha\n", "Content changed");
            }
            else {
                f.unchanged();
            }

            f.expectOutput("mv: overwrite 'mv_b.txt'? [Y/N] ");

            require(
                f.input.peek() == 'n',
                "Incorrect input consumption"
            );
        });
    }

    test("interactive EOF", [] {
        Fixture f;

        f.run({"-i", "mv_a.txt", "mv_b.txt"});

        f.unchanged();
    });

    // No-clobber mode
    test("no clobber and last flag wins", [] {
        Fixture f;

        f.run({"-f", "-n", "-v", "mv_a.txt", "mv_b.txt"});

        f.unchanged();
        f.expectOutput("");
    });

    test("no clobber continues with next source", [] {
        Fixture f;

        auto old = std::make_shared<File>();
        f.dir->addChild("mv_a.txt", old);

        f.run({"-n", "mv_a.txt", "mv_b.txt", "mv_dir"});

        require(f.node("mv_dir/mv_a.txt") == old, "Destination overwritten");
        require(f.node("mv_a.txt") == f.a, "Skipped source changed");
        require(f.missing("mv_b.txt"), "Second source remains");

        f.moved("mv_dir/mv_b.txt", f.b, f.dir.get());
    });

    test("interactive last flag wins and final path", [] {
        Fixture f("yes\n");

        f.dir->addChild("mv_a.txt", std::make_shared<File>());

        f.run({"-n", "-i", "mv_a.txt", "mv_dir//"});

        f.moved("mv_dir/mv_a.txt", f.a, f.dir.get());

        f.expectOutput("mv: overwrite 'mv_dir/mv_a.txt'? [Y/N] ");
    });

    // Verbose mode
    test("verbose rename", [] {
        Fixture f;

        f.run({"-v", "mv_a.txt", "new.txt"});

        f.expectOutput("renamed 'mv_a.txt' -> 'new.txt'\n");
    });

    test("verbose directory path", [] {
        Fixture f;

        f.run({"-v", "mv_a.txt", "mv_dir///"});

        f.expectOutput("renamed 'mv_a.txt' -> 'mv_dir/mv_a.txt'\n");
    });

    // Invalid operations
    auto invalid = [&](
        const std::string& name,
        std::vector<std::string> args,
        std::string expected
    ) {
        test(name, [=] {
            Fixture f("sentinel\n");

            f.error(args, expected);
            f.unchanged();
            f.expectOutput("");

            require(f.input.peek() == 's', "Unexpected input consumption");
            require(f.context.isRunning(), "Shell stopped unexpectedly");
        });
    };

    invalid(
        "missing operands",
        {},
        "mv: missing file operand"
    );

    invalid(
        "missing destination",
        {"mv_a.txt"},
        "mv: missing destination file operand after 'mv_a.txt'"
    );

    invalid(
        "missing source",
        {"missing", "new"},
        "mv: cannot stat 'missing': No such file or directory"
    );

    invalid(
        "empty source",
        {"", "new"},
        "mv: cannot stat '': No such file or directory"
    );

    invalid(
        "empty destination",
        {"mv_a.txt", ""},
        "mv: invalid destination"
    );

    invalid(
        "missing parent",
        {"mv_a.txt", "missing/new"},
        "mv: cannot move 'mv_a.txt' to 'missing/new': No such file or directory"
    );

    invalid(
        "file as parent",
        {"mv_a.txt", "mv_b.txt/new"},
        "mv: cannot move 'mv_a.txt' to 'mv_b.txt/new': Not a directory"
    );

    invalid(
        "multiple sources non-directory",
        {"mv_a.txt", "mv_b.txt", "new"},
        "mv: target 'new' is not a directory"
    );

    invalid(
        "same file",
        {"mv_a.txt", "./mv_a.txt"},
        "mv: 'mv_a.txt' and './mv_a.txt' are the same file"
    );

    invalid(
        "same directory via parent",
        {"mv_dir", "."},
        "mv: 'mv_dir' and './mv_dir' are the same file"
    );

    // Protected paths
    for (const std::string path : {"/", ".", "..", "mv_dir/../", "mv_dir/./"}) {
        invalid(
            "protected source " + path,
            {path, "new"},
            "mv: cannot move '" + path + "' to 'new': Device or resource busy"
        );
    }

    // Directory restrictions
    invalid(
        "move into itself",
        {"mv_dir", "mv_dir"},
        "mv: cannot move 'mv_dir' to a subdirectory of itself, 'mv_dir/mv_dir'"
    );

    invalid(
        "move into descendant",
        {"mv_dir", "mv_dir/sub/new"},
        "mv: cannot move 'mv_dir' to a subdirectory of itself, 'mv_dir/sub/new'"
    );

    invalid(
        "directory over file",
        {"mv_dir", "mv_b.txt"},
        "mv: cannot overwrite non-directory 'mv_b.txt' with directory 'mv_dir'"
    );

    // Trailing slashes
    invalid(
        "source trailing slash on file",
        {"mv_a.txt/", "new"},
        "mv: cannot stat 'mv_a.txt/': Not a directory"
    );

    invalid(
        "destination trailing slash on file",
        {"mv_a.txt", "mv_b.txt/"},
        "mv: cannot move 'mv_a.txt' to 'mv_b.txt/': Not a directory"
    );

    invalid(
        "missing destination trailing slash",
        {"mv_a.txt", "missing/"},
        "mv: cannot move 'mv_a.txt' to 'missing/': No such file or directory"
    );

    // Destination collisions
    test("file over directory collision", [] {
        Fixture f;

        f.dir->addChild("mv_a.txt", std::make_shared<Directory>());

        f.error(
            {"mv_a.txt", "mv_dir"},
            "mv: cannot overwrite directory 'mv_dir/mv_a.txt' with non-directory"
        );

        f.unchanged();
    });

    test("directory over directory collision", [] {
        Fixture f;

        auto d = std::make_shared<Directory>();

        f.fs.getCurrentDirectory()->addChild("other", d);
        d->addChild("mv_dir", std::make_shared<Directory>());

        f.error(
            {"mv_dir", "other"},
            "mv: cannot move 'mv_dir' to 'other/mv_dir': Directory not empty"
        );

        f.unchanged();
    });

    // Partial success
    test("partial success before error", [] {
        Fixture f;

        f.error(
            {"mv_a.txt", "missing", "mv_b.txt", "mv_dir"},
            "mv: cannot stat 'missing': No such file or directory"
        );

        f.moved("mv_dir/mv_a.txt", f.a, f.dir.get());

        require(f.missing("mv_a.txt"), "Moved source remains");
        require(f.node("mv_b.txt") == f.b, "Unprocessed source changed");
    });

    // Summary
    std::cout << "\n=========== MV COMMAND TESTS ===========\n";
    std::cout << "Passed: " << passed << '\n';
    std::cout << "Failed: " << failed << '\n';
    std::cout << "Total:  " << passed + failed << '\n';
    std::cout << "========================================\n";

    return failed == 0 ? 0 : 1;
}