#pragma once

#include <ctime>
#include <string>
#include <vector>

namespace virtual_shell {

std::string formatTime(std::time_t value);
std::string trim(const std::string& value);
std::vector<std::string> tokenizeCommand(const std::string& line);

} // namespace virtual_shell
