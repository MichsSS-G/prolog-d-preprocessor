#pragma once

#include <string>

std::string translate_builtins(std::string text);

bool is_hash_expression(const std::string &text);

std::string remove_hash_expression_marks(const std::string &text);