#include "virtual_shell/Shell.hpp"

#include <cassert>
#include <sstream>
#include <string>

namespace {

bool contains(const std::string& haystack, const std::string& needle) {
    return haystack.find(needle) != std::string::npos;
}

} // namespace

int main() {
    virtual_shell::Shell shell;
    std::istringstream emptyInput;
    std::ostringstream output;

    assert(shell.execute("pwd", emptyInput, output));
    assert(shell.execute("mkdir projects", emptyInput, output));
    assert(shell.execute("cd projects", emptyInput, output));
    assert(shell.execute("touch notes.txt", emptyInput, output));

    std::istringstream editInput("First line\nSecond line\n\n");
    assert(shell.execute("edit notes.txt", editInput, output));
    assert(shell.execute("cat notes.txt", emptyInput, output));
    assert(shell.execute("chmod 7 notes.txt", emptyInput, output));
    assert(shell.execute("stat notes.txt", emptyInput, output));
    assert(shell.execute("cp notes.txt notes-copy.txt", emptyInput, output));
    assert(shell.execute("mv notes-copy.txt archive.txt", emptyInput, output));
    assert(shell.execute("find archive.txt", emptyInput, output));

    const std::string text = output.str();
    assert(contains(text, "/\n"));
    assert(contains(text, "mkdir: created directory 'projects'"));
    assert(contains(text, "touch: created file 'notes.txt'"));
    assert(contains(text, "First line"));
    assert(contains(text, "Mode: -rwx"));
    assert(contains(text, "/projects/archive.txt"));

    return 0;
}
