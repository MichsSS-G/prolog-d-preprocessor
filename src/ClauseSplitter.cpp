#include "ClauseSplitter.hpp"

#include "StringUtils.hpp"

#include <string>
#include <vector>

static void push_clause(std::vector<SourceClause> &clauses, std::string &current_code, std::string &current_comment) {
    const std::string code = trim(current_code);
    const std::string comment = trim(current_comment);

    if (!code.empty() || !comment.empty()) {
        clauses.push_back({code, comment});
    }

    current_code.clear();
    current_comment.clear();
}

std::vector<SourceClause> split_clauses(const std::string &source) {
    std::vector<SourceClause> clauses;

    std::string current_code;
    std::string current_comment;

    bool inside_double_quotes = false;
    bool inside_single_quotes = false;

    std::size_t pos = 0;
    while (pos < source.size()) {
        const char ch = source[pos];

        if (ch == '"' && !inside_single_quotes) {
            inside_double_quotes = !inside_double_quotes;
            current_code += ch;
            ++pos;
            continue;
        }

        if (ch == '\'' && !inside_double_quotes) {
            inside_single_quotes = !inside_single_quotes;
            current_code += ch;
            ++pos;
            continue;
        }

        if (ch == '%' && !inside_double_quotes && !inside_single_quotes) {
            std::string comment;

            while (pos < source.size() && source[pos] != '\n') {
                comment += source[pos];
                ++pos;
            }

            current_comment = comment;

            if (trim(current_code).empty()) {
                push_clause(clauses, current_code, current_comment);
            }

            if (pos < source.size() && source[pos] == '\n') {
                ++pos;
            }

            continue;
        }

        current_code += ch;

        if (ch == '.' && !inside_double_quotes && !inside_single_quotes) {
            push_clause(clauses, current_code, current_comment);
        }

        ++pos;
    }

    push_clause(clauses, current_code, current_comment);

    return clauses;
}