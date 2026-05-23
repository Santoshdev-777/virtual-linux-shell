# Virtual Linux Shell

A professional C++17 command-line project that simulates a small Linux-style file system entirely in memory. It supports familiar commands like `ls`, `cd`, `mkdir`, `touch`, `cat`, `chmod`, `cp`, `mv`, `rm`, `tree`, `find`, and `stat`.

Built by **Santoshdev-777** as a clean data-structures project using tree nodes, parent-child relationships, path resolution, and command parsing.

## Features

- In-memory virtual file system with files, folders, metadata, and permissions
- Linux-like shell commands with absolute and relative path support
- Recursive directory tree display
- File editing and reading inside the shell
- Copy, move, rename, and delete operations
- Smoke tests for core workflows
- CMake project setup plus a Windows PowerShell build script
- GitHub Actions CI template included in `docs/github-actions-ci.yml`

## Project Structure

```text
virtual-linux-shell/
|-- docs/github-actions-ci.yml
|-- include/virtual_shell/
|   |-- FileSystemNode.hpp
|   |-- Shell.hpp
|   |-- Utilities.hpp
|   `-- VirtualFileSystem.hpp
|-- scripts/build.ps1
|-- src/
|   |-- FileSystemNode.cpp
|   |-- Shell.cpp
|   |-- Utilities.cpp
|   |-- VirtualFileSystem.cpp
|   `-- main.cpp
|-- tests/smoke_tests.cpp
|-- CMakeLists.txt
|-- LICENSE
`-- README.md
```

## Build and Run

### Windows PowerShell

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\build.ps1
.\build\vshell.exe
```

The script prints the final executable path. If Windows blocks creation of a local `build` folder, the script automatically uses a temporary build folder instead.

### CMake

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/vshell
```

## Example Session

```text
/>> mkdir projects
mkdir: created directory 'projects'

/>> cd projects
/projects>> touch notes.txt
touch: created file 'notes.txt'

/projects>> edit notes.txt
Enter new contents for notes.txt (finish with an empty line):
Hello from my virtual shell.

edit: updated contents of 'notes.txt'

/projects>> cat notes.txt
Hello from my virtual shell.

/projects>> tree /
.
|-- home
|   `-- user
|       |-- documents
|       |   |-- file1.txt
|       |   `-- file2.txt
|       `-- pictures
|           |-- image1.jpg
|           `-- image2.png
`-- projects
    `-- notes.txt
```

## Supported Commands

| Command | Description |
| --- | --- |
| `help` | Show available commands |
| `ls [P...]` | List files and folders |
| `tree [P...]` | Print directory tree |
| `pwd` | Print current path |
| `cd [DIR]` | Change directory |
| `find N` | Search by file or directory name |
| `stat P...` | Show metadata |
| `mkdir D...` | Create directories |
| `touch F...` | Create files or refresh timestamps |
| `rm [-r] P...` | Remove files, or directories with `-r` |
| `rmdir D...` | Remove empty directories |
| `cp S D` | Copy a file or directory |
| `mv S D` | Move or rename a file or directory |
| `edit P` | Replace file contents interactively |
| `cat P...` | Print file contents |
| `chmod M P...` | Change owner permission mode, where `M` is `0` through `7` |
| `clear` | Clear console output |
| `exit` | Quit the shell |

## Concepts Used

- Tree data structure
- Smart pointers and ownership management
- Recursive traversal
- Path parsing and normalization
- Command dispatch
- File metadata modeling
- Basic automated testing

## CI Template

`docs/github-actions-ci.yml` contains a ready-to-use GitHub Actions workflow for CMake builds and smoke tests.

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.
