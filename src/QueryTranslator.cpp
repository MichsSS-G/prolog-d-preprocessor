#include "QueryTranslator.hpp"

#include "BuiltinTranslator.hpp"
#include "StringUtils.hpp"

bool is_query_clause(const std::string &clause) {
    return !clause.empty() && clause[0] == '?';
}

std::string translate_query(const std::string &clause, NameMangler &name_mangler) {
    std::string query = clause;

    if (!query.empty() && query[0] == '?') {
        query.erase(0, 1);
    }

    if (!query.empty() && query.back() == '.') {
        query.pop_back();
    }

    query = trim(query);

    if (query.rfind("ТИХО,", 0) == 0) {
        query.erase(0, std::string("ТИХО,").length());
    }

    query = trim(query);
    query = translate_builtins(query);
    query = name_mangler.mangle_user_identifiers(query);

    return ":- initialization(main).\n\nmain :-\n    " + query + ".\n";
}