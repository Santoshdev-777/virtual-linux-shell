#include "virtual_shell/Shell.hpp"

#include <iostream>

int main() {
    virtual_shell::Shell shell;
    shell.run(std::cin, std::cout);
    std::cout << '\n';
    return 0;
}
