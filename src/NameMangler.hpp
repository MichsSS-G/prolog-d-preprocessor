#pragma once

#include <map>
#include <string>

class NameMangler {
public:
    std::string mangle_user_identifiers(const std::string &text);

private:
    std::map<std::string, std::string> name_map_;

    static bool is_ascii_identifier_char(unsigned char ch);

    static bool is_non_ascii(unsigned char ch);

    static bool is_identifier_char(unsigned char ch);

    static bool contains_non_ascii(const std::string &token);

    std::string get_mangled_name(const std::string &original_name);
};