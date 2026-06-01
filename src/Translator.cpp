#include "Translator.hpp"

#include "BuiltinTranslator.hpp"
#include "ClauseSplitter.hpp"
#include "HashExpressionTranslator.hpp"
#include "NameMangler.hpp"
#include "QueryTranslator.hpp"
#include "StringUtils.hpp"
#include "RuntimeLibraryGenerator.hpp"

#include <sstream>
#include <string>
#include <vector>

std::string Translator::translate(const std::string &source) {
    const std::vector<SourceClause> clauses = split_clauses(source);

    std::ostringstream program;
    std::ostringstream main;

    NameMangler name_mangler;
    HashExpressionTranslator hash_expression_translator;

    for (const SourceClause &clause : clauses) {
        const std::string code = trim(clause.code);
        const std::string comment = trim(clause.comment);

        if (code.empty()) {
            if (!comment.empty()) {
                program << comment << "\n";
            }

            continue;
        }

        if (is_query_clause(code)) {
            main << translate_query(code, name_mangler);

            if (!comment.empty()) {
                program << comment << "\n";
            }

            continue;
        }

        std::string translated_clause = translate_builtins(code);
        translated_clause = hash_expression_translator.translate_hash_expressions_in_clause(translated_clause);
        translated_clause = name_mangler.mangle_user_identifiers(translated_clause);

        program << translated_clause;

        if (!comment.empty()) {
            program << " " << comment;
        }

        program << "\n";
    }

    return main.str() + "\n" + generate_runtime_library() + "\n" + program.str();
}