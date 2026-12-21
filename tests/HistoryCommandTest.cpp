#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>

#include "commands/HistoryCommand.hpp"
#include "core/context.hpp"
#include "filesystem/FileSystem.hpp"
#include "shell/shell.hpp"

int main() {
    FileSystem fs;
    std::stringstream input;
    std::stringstream output;

    Context context(fs, input, output);
    HistoryCommand history;

    int passed = 0;
    int failed = 0;

    auto check = [&](bool condition, const std::string& name) {
        if (condition) {
            std::cout << "[PASS] HISTORY: " << name << "\n";
            ++passed;
        } else {
            std::cout << "[FAIL] HISTORY: " << name << "\n";
            ++failed;
        }
    };

    auto resetOutput = [&]() {
        output.str("");
        output.clear();
    };

    auto runTest = [&](
        const std::string& name,
        const std::string& expected
    ) {
        resetOutput();

        try {
            history.execute({}, context);

            std::string result = output.str();

            check(result == expected, name);

            if (result != expected) {
                std::cout << "Expected:\n" << expected;
                std::cout << "Actual:\n" << result;
            }

        } catch (const std::exception& error) {
            check(false, name);
            std::cout << "       " << error.what() << "\n";
        }
    };

    // Test 1: Initially empty history
    check(
        context.getHistory().empty(),
        "initially empty history"
    );

    // Test 2: Display empty history
    runTest(
        "display empty history",
        ""
    );

    // Test 3: Store a single command
    context.addHistory("pwd");

    check(
        context.getHistory().size() == 1 &&
        context.getHistory()[0] == "pwd",
        "store a single command"
    );

    // Test 4: Display a single command
    runTest(
        "display a single command",
        "    1  pwd\n"
    );

    // Test 5: Preserve command order
    context.addHistory("ls");
    context.addHistory("cd Documents");

    check(
        context.getHistory() ==
            std::vector<std::string>{
                "pwd",
                "ls",
                "cd Documents"
            },
        "preserve command order"
    );

    // Test 6: Preserve duplicate commands
    context.addHistory("ls");

    check(
        context.getHistory().size() == 4 &&
        context.getHistory()[1] == "ls" &&
        context.getHistory()[3] == "ls",
        "preserve duplicate commands"
    );

    // Test 7: Preserve raw command text
    context.addHistory("  cd ~  ");
    context.addHistory("ls *.cpp");

    check(
        context.getHistory().size() == 6 &&
        context.getHistory()[4] == "  cd ~  " &&
        context.getHistory()[5] == "ls *.cpp",
        "preserve raw command text"
    );

    // Test 8: Output formatting and numbering
    runTest(
        "output formatting and numbering",
        "    1  pwd\n"
        "    2  ls\n"
        "    3  cd Documents\n"
        "    4  ls\n"
        "    5    cd ~  \n"
        "    6  ls *.cpp\n"
    );

    // Test 9: Display newly added commands
    context.addHistory("history");

    runTest(
        "display newly added commands",
        "    1  pwd\n"
        "    2  ls\n"
        "    3  cd Documents\n"
        "    4  ls\n"
        "    5    cd ~  \n"
        "    6  ls *.cpp\n"
        "    7  history\n"
    );

    // Test 10: Two-digit numbering
    context.addHistory("tree");
    context.addHistory("help");
    context.addHistory("pwd");
    context.addHistory("ls");

    runTest(
        "two-digit numbering",
        "    1  pwd\n"
        "    2  ls\n"
        "    3  cd Documents\n"
        "    4  ls\n"
        "    5    cd ~  \n"
        "    6  ls *.cpp\n"
        "    7  history\n"
        "    8  tree\n"
        "    9  help\n"
        "   10  pwd\n"
        "   11  ls\n"
    );

    // Test 11: History must not modify stored commands
    auto previousHistory = context.getHistory();

    resetOutput();

    try {
        history.execute({}, context);

        check(
            context.getHistory() == previousHistory,
            "display does not modify history"
        );

    } catch (const std::exception& error) {
        check(false, "display does not modify history");
        std::cout << "       " << error.what() << "\n";
    }

    // Test 12: Reject extra arguments
    resetOutput();

    bool correctError = false;
    std::string actualError;

    try {
        history.execute({"5"}, context);

    } catch (const std::runtime_error& error) {
        actualError = error.what();

        correctError =
            actualError == "history: too many arguments";

    } catch (const std::exception& error) {
        actualError = error.what();
    }

    check(
        correctError,
        "reject extra arguments"
    );

    if (!correctError) {
        std::cout << "Actual error: "
                  << actualError << "\n";
    }

    // Test 13: No output on error
    check(
        output.str().empty(),
        "no output on error"
    );

    // Test 14: Preserve history on error
    check(
        context.getHistory() == previousHistory,
        "preserve history on error"
    );

    // Test 15: Command description
    check(
        history.getDescription() ==
            "Display the command history.",
        "command description"
    );

    // Test 16: Independent contexts
    FileSystem secondFs;
    std::stringstream secondInput;
    std::stringstream secondOutput;

    Context secondContext(
        secondFs,
        secondInput,
        secondOutput
    );

    secondContext.addHistory("tree");

    check(
        secondContext.getHistory() ==
            std::vector<std::string>{"tree"} &&
        context.getHistory() == previousHistory,
        "independent context histories"
    );

    // Shell integration tests
    FileSystem shellFs;

    std::stringstream shellInput(
        "\n"
        "   \n"
        "\t\n"
        "pwd\n"
        "pwd\n"
        "unknown_command\n"
        "cd ~\n"
        "ls *.cpp\n"
        "history\n"
        "exit\n"
    );

    std::stringstream shellOutput;

    Context shellContext(
        shellFs,
        shellInput,
        shellOutput
    );

    Shell shell(shellContext);

    bool shellCompleted = true;

    try {
        shell.run();

    } catch (const std::exception& error) {
        shellCompleted = false;
        std::cout << "Shell error: "
                  << error.what() << "\n";
    }

    const auto& shellHistory = shellContext.getHistory();

    // Test 17: Automatic command recording
    const std::vector<std::string> expectedHistory = {
        "pwd",
        "pwd",
        "unknown_command",
        "cd ~",
        "ls *.cpp",
        "history",
        "exit"
    };

    check(
        shellCompleted &&
        shellHistory == expectedHistory,
        "automatic shell history recording"
    );

    // Test 18: Ignore empty and whitespace-only input
    bool hasEmptyEntry = false;

    for (const auto& entry : shellHistory) {
        if (entry.find_first_not_of(" \t\r\n")
                == std::string::npos) {
            hasEmptyEntry = true;
            break;
        }
    }

    check(
        shellCompleted &&
        !shellHistory.empty() &&
        !hasEmptyEntry,
        "ignore empty and whitespace-only input"
    );

    // Test 19: Record invalid commands
    bool invalidCommandRecorded = false;

    for (const auto& entry : shellHistory) {
        if (entry == "unknown_command") {
            invalidCommandRecorded = true;
            break;
        }
    }

    check(
        shellCompleted &&
        invalidCommandRecorded,
        "record invalid commands"
    );

    // Test 20: Record and display history itself
    check(
        shellCompleted &&
        shellOutput.str().find(
            "    6  history\n"
        ) != std::string::npos,
        "record and display history itself"
    );

    // Test 21: Record commands before expansion
    check(
        shellCompleted &&
        shellHistory.size() >= 5 &&
        shellHistory[3] == "cd ~" &&
        shellHistory[4] == "ls *.cpp",
        "record commands before expansion"
    );

    std::cout << "\nPassed: " << passed << "\n";
    std::cout << "Failed: " << failed << "\n";

    return failed == 0 ? 0 : 1;
}
