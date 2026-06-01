#include "HashExpressionTranslator.hpp"

#include "ArgumentParser.hpp"

#include <string>
#include <vector>

std::string HashExpressionTranslator::make_temp_variable() {
    ++temp_counter_;
    return "tmp_" + std::to_string(temp_counter_);
}

std::string HashExpressionTranslator::translate_hash_expressions_in_arguments(const std::string &text) {
    std::string result;
    std::vector<std::string> prefix_goals;

    bool inside_double_quotes = false;
    bool inside_single_quotes = false;

    std::size_t pos = 0;
    while (pos < text.size()) {
        const char ch = text[pos];

        if (ch == '"' && !inside_single_quotes) {
            inside_double_quotes = !inside_double_quotes;
            result += ch;
            ++pos;
            continue;
        }

        if (ch == '\'' && !inside_double_quotes) {
            inside_single_quotes = !inside_single_quotes;
            result += ch;
            ++pos;
            continue;
        }

        if (inside_double_quotes || inside_single_quotes) {
            result += ch;
            ++pos;
            continue;
        }

        if (ch != '#') {
            result += ch;
            ++pos;
            continue;
        }

        const std::size_t expression_begin = pos + 1;
        const std::size_t expression_end = text.find('#', expression_begin);

        if (expression_end == std::string::npos) {
            result += ch;
            ++pos;
            continue;
        }

        const std::string expression = text.substr(expression_begin, expression_end - expression_begin);
        const std::string temp_variable = make_temp_variable();

        prefix_goals.push_back(temp_variable + " is " + expression);
        result += temp_variable;

        pos = expression_end + 1;
    }

    if (prefix_goals.empty()) {
        return result;
    }

    std::string translated;

    for (const std::string &goal : prefix_goals) {
        if (!translated.empty()) {
            translated += ",";
        }

        translated += goal;
    }

    translated += ",";
    translated += result;

    return translated;
}

std::string HashExpressionTranslator::translate_hash_expressions_in_clause(const std::string &clause) {
    const std::size_t rule_separator_pos = clause.find(":-");

    if (rule_separator_pos == std::string::npos) {
        return clause;
    }

    const std::string head = clause.substr(0, rule_separator_pos + 2);
    const std::string body = clause.substr(rule_separator_pos + 2);

    const std::vector<std::string> goals = split_top_level_arguments(body);

    std::string translated_body;

    for (std::size_t i = 0; i < goals.size(); ++i) {
        if (i > 0) {
            translated_body += ",";
        }

        translated_body += translate_hash_expressions_in_arguments(goals[i]);
    }

    return head + translated_body;
}