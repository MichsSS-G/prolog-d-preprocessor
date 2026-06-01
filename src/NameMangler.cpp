#include "NameMangler.hpp"

#include <cctype>

bool NameMangler::is_ascii_identifier_char(unsigned char ch) {
    return std::isalnum(ch) || ch == '_';
}

bool NameMangler::is_non_ascii(unsigned char ch) {
    return ch >= 128;
}

bool NameMangler::is_identifier_char(unsigned char ch) {
    return is_ascii_identifier_char(ch) || is_non_ascii(ch);
}

bool NameMangler::contains_non_ascii(const std::string &token) {
    for (unsigned char ch : token) {
        if (is_non_ascii(ch)) {
            return true;
        }
    }
    return false;
}

std::string NameMangler::get_mangled_name(const std::string &original_name) {
    const auto it = name_map_.find(original_name);
    if (it != name_map_.end()) {
        return it->second;
    }

    const std::string generated_name = "p_" + std::to_string(name_map_.size() + 1);
    name_map_[original_name] = generated_name;
    return generated_name;
}

std::string NameMangler::mangle_user_identifiers(const std::string &text) {
    std::string result;

    bool inside_double_quotes = false;
    bool inside_single_quotes = false;

    std::size_t pos = 0;
    while (pos < text.size()) {
        const unsigned char ch = static_cast<unsigned char>(text[pos]);

        if (ch == '"' && !inside_single_quotes) {
            inside_double_quotes = !inside_double_quotes;
            result += text[pos];
            ++pos;
            continue;
        }

        if (ch == '\'' && !inside_double_quotes) {
            inside_single_quotes = !inside_single_quotes;
            result += text[pos];
            ++pos;
            continue;
        }

        if (inside_double_quotes || inside_single_quotes) {
            result += text[pos];
            ++pos;
            continue;
        }

        if (is_identifier_char(ch)) {
            const std::size_t start = pos;

            while (pos < text.size()) {
                const unsigned char current = static_cast<unsigned char>(text[pos]);
                if (!is_identifier_char(current)) {
                    break;
                }

                ++pos;
            }

            const std::string token = text.substr(start, pos - start);

            if (contains_non_ascii(token)) {
                result += get_mangled_name(token);
            } else {
                result += token;
            }

            continue;
        }

        result += text[pos];
        ++pos;
    }

    return result;
}