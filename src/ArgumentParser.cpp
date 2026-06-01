#include "ArgumentParser.hpp"

#include "StringUtils.hpp"

std::vector<std::string> split_top_level_arguments(const std::string &text) {
    std::vector<std::string> args;
    std::string current;

    int parentheses_depth = 0;
    bool inside_double_quotes = false;
    bool inside_single_quotes = false;
    bool inside_hash_expression = false;

    for (char ch : text) {
        if (ch == '"' && !inside_single_quotes && !inside_hash_expression) {
            inside_double_quotes = !inside_double_quotes;
        } else if (ch == '\'' && !inside_double_quotes && !inside_hash_expression) {
            inside_single_quotes = !inside_single_quotes;
        } else if (ch == '#' && !inside_double_quotes && !inside_single_quotes) {
            inside_hash_expression = !inside_hash_expression;
        } else if (ch == '(' && !inside_double_quotes && !inside_single_quotes && !inside_hash_expression) {
            ++parentheses_depth;
        } else if (ch == ')' && !inside_double_quotes && !inside_single_quotes && !inside_hash_expression) {
            --parentheses_depth;
        }

        if (ch == ',' &&
            parentheses_depth == 0 &&
            !inside_double_quotes &&
            !inside_single_quotes &&
            !inside_hash_expression) {
            args.push_back(trim(current));
            current.clear();
        } else {
            current += ch;
        }
    }

    if (!current.empty()) {
        args.push_back(trim(current));
    }

    return args;
}