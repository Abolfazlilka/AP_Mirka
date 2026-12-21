<div align="center">
  <img src="assets/mirka-logo.png" alt="Mirka — penguin mascot and wordmark" width="500" />

  <h1>Mirka</h1>
  <p><strong>A Linux-inspired shell and virtual filesystem simulator, built in modern C++.</strong></p>
  <p>
    <img alt="C++17" src="https://img.shields.io/badge/C%2B%2B-17-60a5fa?style=flat-square&logo=cplusplus" />
    <img alt="CMake" src="https://img.shields.io/badge/Build-CMake-818cf8?style=flat-square&logo=cmake" />
    <img alt="Interface" src="https://img.shields.io/badge/Interface-CLI-a78bfa?style=flat-square" />
    <img alt="Status" src="https://img.shields.io/badge/Status-In%20development-67e8f9?style=flat-square" />
  </p>
  <p><a href="https://github.com/Abolfazlilka/AP_Mirka/actions/workflows/ci.yml"><img alt="Mirka CI" src="https://github.com/Abolfazlilka/AP_Mirka/actions/workflows/ci.yml/badge.svg?branch=main" /></a></p>
  <p><a href="#getting-started">Getting started</a> · <a href="#command-reference">Commands</a> · <a href="#architecture">Architecture</a> · <a href="#testing">Testing</a> · <a href="#contributing">Contributing</a></p>
</div>

---

## Overview

**Mirka** is an educational, object-oriented simulation of a Linux command-line environment. It brings together a virtual filesystem, a command interpreter, path resolution and a terminal interface in a single C++17 application.

Rather than executing native Linux commands against the host filesystem, Mirka implements its own command behavior over an in-memory hierarchy of files and directories. The project is intended to explore software architecture, polymorphism, ownership, parsing and collaborative development through a practical systems-inspired application.

> Mirka is a simulator, not a Linux distribution, kernel, or full POSIX-compatible shell. Virtual files are not host files, and persistent storage is not currently documented as a supported feature.

## Highlights

- **Virtual filesystem:** hierarchical files and directories with a predefined initial environment.
- **Interactive shell:** command dispatch, tokenization, dynamic working-directory prompt and centralized exception handling.
- **Command history:** view previously entered shell commands using `history`.
- **Path resolution:** absolute and relative paths, `.` and `..`, and home-directory expansion with `~`.
- **Wildcard expansion:** support for `*`, `?` and bracket character sets, within the implemented matcher’s limits.
- **File operations:** inspect, navigate, list, edit, rename and move virtual filesystem entries.
- **Terminal experience:** gradient startup banner, screen clearing and a coordinated pastel ANSI color palette.
- **Modular design:** separate filesystem, shell, command and context components, with dedicated test programs.

## Getting started

### Prerequisites

| Requirement | Purpose |
| --- | --- |
| C++17-compatible compiler | Compile the simulator |
| CMake 3.16+ | Configure and build the project |
| Git | Clone the repository |
| UTF-8 / ANSI-capable terminal | Display the banner and colors correctly |

CLion is a convenient development environment, but is not required for a command-line build.

### Clone and build

```sh
git clone https://github.com/Abolfazlilka/AP_Mirka.git
cd AP_Mirka
cmake -S . -B build
cmake --build build
```

### Run

Linux / macOS (single-configuration build):

```sh
./build/linux_simulator
```

Windows Command Prompt (single-configuration build):

```bat
chcp 65001
build\linux_simulator.exe
```

For a multi-configuration generator, the executable may instead be under `build/Debug/`. For a CLion debug build, the usual path is `cmake-build-debug/linux_simulator.exe` on Windows.

Use Windows Terminal or another ANSI True Color-capable terminal if the IDE output console displays escape sequences literally. Save source files containing Unicode artwork as UTF-8.

## A first session

The following example illustrates a session in the virtual home directory. Colors are disabled by default.

```text
Mirka@linux-sim:~$ pwd
/home/ali
Mirka@linux-sim:~$ cd Documents
Mirka@linux-sim:~/Documents$ nano demo.txt
Hello Mirka!
:wq
[nano] saved 'demo.txt' (13 bytes)
Mirka@linux-sim:~/Documents$ mv -v demo.txt renamed.txt
renamed 'demo.txt' -> 'renamed.txt'
Mirka@linux-sim:~/Documents$ exit
```

## Command reference

| Command | Syntax | Description |
| --- | --- | --- |
| `pwd` | `pwd` | Print the current virtual directory. |
| `cd` | `cd [path]` | Change the working directory. |
| `ls` | `ls [-a] [-l] [path ...]` | List entries; include hidden entries or long-format metadata. |
| `file` | `file <path> [...]` | Inspect the type of virtual filesystem entries. |
| `nano` | `nano <path>` | Create or append text to a virtual file. |
| `mv` | `mv [-i] [-f] [-n] [-v] <source>... <destination>` | Rename or move entries. |
| `clear` | `clear` | Clear the terminal display. |
| `help` | `help` | Show available commands. |
| `tree` | `tree` | Display the directory hierarchy. |
| `history` | `history` | Display command history. |
| `exit` | `exit` | End the interactive session. |

### Listing and navigation

```sh
ls -a -l
ls Documents lab
cd ~/Documents
cd ..
file Documents/notes.txt
```

### Editing files

Mirka’s `nano` is a simplified line-based editor, not the full GNU nano interface. Enter text line by line; use `:wq` to save and `:q` to cancel. Existing file content is preserved when appending.

### Moving files

| Option | Behavior |
| --- | --- |
| `-i` | Ask before overwriting an existing destination file. |
| `-f` | Force overwrite where supported (default mode). |
| `-n` | Skip overwriting an existing destination. |
| `-v` | Print successful move or rename operations. |

```sh
mv -v old.txt new.txt
mv -i new.txt Documents/notes.txt
mv -n a.txt b.txt
```

An interactive confirmation is only expected when an existing destination would be overwritten. These examples assume the relevant source files exist.

### Command history

Use `history` to inspect previously entered shell commands.

```sh
pwd
ls
history
```

### Wildcards

```sh
ls lab/*.txt
ls lab/name??.py
ls lab/[ab].txt
```

Wildcard matching is a supported subset of shell globbing; full Bash compatibility, recursive globbing and character ranges are not claimed.

## Terminal preview

![Illustrative Mirka terminal concept](assets/terminal-demo.webp)

*Generated terminal illustration, not an actual execution screenshot. See the text examples for supported behavior.*

## Terminal theme

Mirka uses ANSI escape sequences to render a cyan-to-purple startup banner and a pastel interface. Shared color constants live in `include/core/Colors.hpp`.

| Element | Color | Hex |
| --- | --- | --- |
| User and host | Cyan | `#67E8F9` |
| Current path / listing headings | Lavender | `#C4B5FD` |
| Directories | Pastel blue | `#93C5FD` |
| Errors | Rose | `#FDA4AF` |
| Success | Mint | `#86EFAC` |
| Confirmation | Soft yellow | `#FDE68A` |
| Secondary text | Slate | `#94A3B8` |

The logo above is the project mascot; the terminal startup banner currently displays the MIRKA wordmark rather than the penguin image.

### Startup options

The banner is enabled by default, while terminal colors are disabled by default. Pass `--color` to enable colors, or `--no-banner` to suppress the banner at startup and after `clear`. These are executable arguments, not shell commands.

| Option | Behavior |
| --- | --- |
| `--color` | Enable colored terminal output. |
| `--no-banner` | Disable the startup and clear-screen banner. |

```sh
./build/linux_simulator --no-banner --color
```

## Architecture

Mirka separates command interpretation from filesystem operations. Commands receive a shared execution context rather than owning the entire shell.

```mermaid
flowchart TD
    U[User input] --> S[Shell]
    S --> T[Tokenizer]
    T --> W[Expansion / wildcard matching]
    W --> D[Command dispatch]
    D --> C[Command implementation]
    C --> X[Context]
    X --> F[FileSystem]
    C --> P[PathResolver]
    P --> F
    F --> N[Node hierarchy]
    N --> FI[File]
    N --> DI[Directory]
    C --> O[Output stream]
    S --> O
```

| Component | Responsibility |
| --- | --- |
| `Node` | Common filesystem abstraction and parent relationship. |
| `File` | Text content and size. |
| `Directory` | Child entries and directory operations. |
| `FileSystem` | Root, current directory and initial virtual environment. |
| `PathResolver` | Resolve paths into filesystem nodes. |
| `Shell` | Interactive loop, prompt, dispatch and error reporting. |
| `Tokenizer` / wildcard matcher | Prepare input and expand supported patterns. |
| `Command` | Polymorphic interface for command implementations. |
| `Context` | Access to filesystem, input, output and session state. |

The flowchart above is a conceptual view of command execution.

### Live class diagram

![Automatically generated Mirka class diagram](docs/class-diagram.svg)

The class diagram is regenerated from C++ source by Doxygen and Graphviz whenever source changes reach `main`. It shows project classes, their declared members, inheritance and direct member-type associations, including newly added command classes such as `HistoryCommand`. The first successful workflow run creates the SVG; it is not maintained by hand. See [the workflow](.github/workflows/readme.yml) for details.

### Repository layout

```text
AP_Mirka/
├── CMakeLists.txt
├── README.md
├── assets/
│   ├── mirka-logo.png
│   └── terminal-demo.webp
├── docs/
│   ├── Doxyfile
│   ├── generate_uml.py
│   ├── update_readme.py
│   └── class-diagram.svg
├── include/
│   ├── commands/
│   ├── core/
│   ├── filesystem/
│   └── shell/
├── src/
│   ├── main.cpp
│   ├── commands/
│   ├── core/
│   ├── filesystem/
│   └── shell/
└── tests/
```

## Testing

The shared static library `mirka_core` is linked by the simulator and test executables. CTest registers the test targets when `BUILD_TESTING` is enabled (default).

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --config Debug
cd build
ctest -C Debug --output-on-failure
```

Use `-DBUILD_TESTING=OFF` at configuration time to build without tests.

### Automated project inventory

<!-- MIRKA:BEGIN -->
- Command implementations: **11**
- Registered CTest targets: **11**
- Targets: `path_resolver_test`, `wildcard_test`, `ls_test`, `exit_test`, `nano_test`, `file_test`, `mv_test`, `help_test`, `clear_test`, `tree_test`, `history_test`
<!-- MIRKA:END -->

The inventory is refreshed from source files and CMake on `main`. Counts refer to test executables, not individual assertions.

### Continuous integration

[Mirka CI](https://github.com/Abolfazlilka/AP_Mirka/actions/workflows/ci.yml) configures, builds and runs CTest on Ubuntu only after a pull request is merged into `main`, testing the resulting merge commit. Pull requests closed without merging, direct pushes and manual runs do not execute the test job. Telegram reports use the existing bot configuration when secrets are available. The badge reflects GitHub's actual run status, not a manually asserted pass rate.

## Development status

The current development configuration includes eleven commands, including `history`, opt-in terminal colors, a configurable banner, and eleven registered CTest targets. The latest reported CI run before History integration passed eight of ten test suites; `FileCommandTest` and `MvCommandTest` had failures. The updated eleven-suite configuration and cross-platform behavior remain to be verified. The documentation workflow validates generated files on pull requests and commits the class diagram and inventory on `main`.

## Contributing

The project follows a feature-branch and pull-request workflow. Branches use the format `<member>/feature/<feature-name>` for features and `<member>/fix/<fix-name>` for fixes.

```sh
git switch main
git pull origin main
git switch -c abolfazl/feature/example
```

Commit messages follow `type(scope): description` and are written in English.

```text
feat(shell): add startup banner and terminal colorization
fix(filesystem): handle invalid paths
test(commands): cover command edge cases
docs(readme): document simulator usage
```

Keep changes focused, build before submitting, avoid committing build artifacts (the generated documentation SVG is an intentional exception), and document testing and reviewer notes in each pull request. Project phase deliveries use tags such as `phase-1` through `phase-4`.

## Team

| Contributor | Primary responsibility |
| --- | --- |
| [Abolfazl](https://github.com/Abolfazlilka) | Shell, command infrastructure, tokenizer, wildcard expansion, `mv`, `nano`, `exit`, terminal experience |
| [Iliya](https://github.com/iliyasis) | Filesystem, path resolution, `pwd`, `cd`, `ls`, `file`, `history`, core tests |

Architecture decisions, integration, documentation and final review are shared responsibilities.

## License

No license is asserted in this document. Refer to the repository for any applicable license or usage terms.

---

<div align="center">
  <strong>Mirka</strong><br />
  A small virtual world. A familiar command line.<br />
  Built with C++ and curiosity.
</div>
