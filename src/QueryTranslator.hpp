#pragma once

#include "NameMangler.hpp"

#include <string>

bool is_query_clause(const std::string &clause);

std::string translate_query(const std::string &clause, NameMangler &name_mangler);