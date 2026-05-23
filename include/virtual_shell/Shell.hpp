#pragma once

#include "virtual_shell/VirtualFileSystem.hpp"

#include <iosfwd>
#include <string>

namespace virtual_shell {

class Shell {
public:
    Shell();

    void run(std::istream& input, std::ostream& output);
    bool execute(const std::string& line, std::istream& input, std::ostream& output);

private:
    VirtualFileSystem fileSystem_;
    bool running_;

    void printHelp(std::ostream& output) const;
    void printPrompt(std::ostream& output) const;
};

} // namespace virtual_shell
