#include "StringUtils.hpp"

std::string trim(const std::string &text) {
    const std::string whitespace = " \t\r\n";

    const std::size_t begin = text.find_first_not_of(whitespace);
    if (begin == std::string::npos) {
        return "";
    }

    const std::size_t end = text.find_last_not_of(whitespace);
    return text.substr(begin, end - begin + 1);
}

void replace_all(std::string &text, const std::string &from, const std::string &to) {
    if (from.empty()) {
        return;
    }

    std::size_t pos = 0;
    while ((pos = text.find(from, pos)) != std::string::npos) {
        text.replace(pos, from.length(), to);
        pos += to.length();
    }
}