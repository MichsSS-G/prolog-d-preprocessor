#pragma once

#include <string>

class HashExpressionTranslator {
public:
    std::string translate_hash_expressions_in_clause(const std::string &clause);

private:
    int temp_counter_ = 0;

    std::string make_temp_variable();

    std::string translate_hash_expressions_in_arguments(const std::string &text);
};