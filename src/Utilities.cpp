#include "virtual_shell/Utilities.hpp"

#include <iomanip>
#include <sstream>

namespace virtual_shell {

std::string formatTime(std::time_t value) {
    std::tm localTime{};

#if defined(_WIN32) || defined(_WIN64)
    localtime_s(&localTime, &value);
#else
    localtime_r(&value, &localTime);
#endif

    std::ostringstream output;
    output << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S");
    return output.str();
}

std::string trim(const std::string& value) {
    const auto start = value.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";
    }

    const auto end = value.find_last_not_of(" \t\r\n");
    return value.substr(start, end - start + 1);
}

std::vector<std::string> tokenizeCommand(const std::string& line) {
    std::vector<std::string> tokens;
    std::istringstream input(line);
    std::string token;

    while (input >> std::quoted(token)) {
        tokens.push_back(token);
    }

    return tokens;
}

} // namespace virtual_shell
