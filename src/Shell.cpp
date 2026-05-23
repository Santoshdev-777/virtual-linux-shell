#include "virtual_shell/Shell.hpp"

#include "virtual_shell/Utilities.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace virtual_shell {

Shell::Shell()
    : running_(true) {}

void Shell::run(std::istream& input, std::ostream& output) {
    output << "Virtual Linux Shell\n";
    printHelp(output);
    output << '\n';
    printPrompt(output);

    std::string line;
    while (std::getline(input, line)) {
        execute(line, input, output);

        if (!running_) {
            break;
        }

        output << '\n';
        printPrompt(output);
    }
}

bool Shell::execute(const std::string& line, std::istream& input, std::ostream& output) {
    const auto cleanedLine = trim(line);
    if (cleanedLine.empty()) {
        return true;
    }

    auto args = tokenizeCommand(cleanedLine);
    if (args.empty()) {
        return true;
    }

    const auto command = args.front();
    args.erase(args.begin());

    if (command == "help") {
        printHelp(output);
    } else if (command == "ls") {
        fileSystem_.list(args, output);
    } else if (command == "tree") {
        fileSystem_.tree(args, output);
    } else if (command == "pwd") {
        output << fileSystem_.workingDirectoryPath() << '\n';
    } else if (command == "cd") {
        fileSystem_.changeDirectory(args.empty() ? "/" : args.front(), output);
    } else if (command == "find") {
        if (args.empty()) {
            output << "find: missing operand\n";
        } else {
            fileSystem_.find(args, output);
        }
    } else if (command == "stat") {
        if (args.empty()) {
            output << "stat: missing operand\n";
        } else {
            fileSystem_.printStats(args, output);
        }
    } else if (command == "mkdir") {
        if (args.empty()) {
            output << "mkdir: missing operand\n";
        } else {
            for (const auto& path : args) {
                fileSystem_.makeDirectory(path, output);
            }
        }
    } else if (command == "touch") {
        if (args.empty()) {
            output << "touch: missing operand\n";
        } else {
            for (const auto& path : args) {
                fileSystem_.makeFile(path, output);
            }
        }
    } else if (command == "rm") {
        bool recursive = false;
        std::vector<std::string> paths;

        for (const auto& arg : args) {
            if (arg == "-r" || arg == "-R" || arg == "--recursive") {
                recursive = true;
            } else {
                paths.push_back(arg);
            }
        }

        if (paths.empty()) {
            output << "rm: missing operand\n";
        } else {
            for (const auto& path : paths) {
                fileSystem_.remove(path, recursive, false, output);
            }
        }
    } else if (command == "rmdir") {
        if (args.empty()) {
            output << "rmdir: missing operand\n";
        } else {
            for (const auto& path : args) {
                fileSystem_.remove(path, false, true, output);
            }
        }
    } else if (command == "cp") {
        if (args.size() != 2) {
            output << "cp: expected source and destination\n";
        } else {
            fileSystem_.copy(args[0], args[1], output);
        }
    } else if (command == "mv") {
        if (args.size() != 2) {
            output << "mv: expected source and destination\n";
        } else {
            fileSystem_.move(args[0], args[1], output);
        }
    } else if (command == "edit") {
        if (args.empty()) {
            output << "edit: missing operand\n";
        } else {
            output << "Enter new contents for " << args.front() << " (finish with an empty line):\n";
            std::vector<std::string> lines;
            std::string contentLine;
            while (std::getline(input, contentLine)) {
                if (contentLine.empty()) {
                    break;
                }
                lines.push_back(contentLine);
            }
            fileSystem_.edit(args.front(), lines, output);
        }
    } else if (command == "cat") {
        if (args.empty()) {
            output << "cat: missing operand\n";
        } else {
            for (const auto& path : args) {
                fileSystem_.cat(path, output);
            }
        }
    } else if (command == "chmod") {
        if (args.size() < 2) {
            output << "chmod: missing operand\n";
        } else {
            const auto mode = args.front();
            args.erase(args.begin());
            for (const auto& path : args) {
                fileSystem_.chmod(mode, path, output);
            }
        }
    } else if (command == "clear") {
        output << "\033[2J\033[H";
    } else if (command == "exit") {
        running_ = false;
    } else {
        output << command << ": command not found\n";
    }

    return running_;
}

void Shell::printHelp(std::ostream& output) const {
    output << "*** Follows the syntax of familiar Linux shell commands ***\n\n"
           << "  help          print this message\n"
           << "  ls [P...]     list files and directories\n"
           << "  tree [P...]   print a directory tree\n"
           << "  pwd           print the current working directory\n"
           << "  cd [DIR]      change directory; no argument returns to /\n"
           << "  find N        find files or directories by name\n"
           << "  stat P...     print metadata for paths\n"
           << "  mkdir D...    create directories\n"
           << "  touch F...    create files or refresh timestamps\n"
           << "  rm [-r] P...  remove files; use -r for directories\n"
           << "  rmdir D...    remove empty directories\n"
           << "  cp S D        copy a file or directory\n"
           << "  mv S D        move or rename a file or directory\n"
           << "  edit P        replace file contents interactively\n"
           << "  cat P...      print file contents\n"
           << "  chmod M P...  change owner permission mode, M is 0-7\n"
           << "  clear         clear the console\n"
           << "  exit          exit the shell\n";
}

void Shell::printPrompt(std::ostream& output) const {
    output << fileSystem_.workingDirectoryPath() << ">> ";
}

} // namespace virtual_shell
