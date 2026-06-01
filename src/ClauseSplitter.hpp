#pragma once

#include <string>
#include <vector>

struct SourceClause {
    std::string code;
    std::string comment;
};

std::vector<SourceClause> split_clauses(const std::string &source);