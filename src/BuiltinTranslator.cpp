#include "BuiltinTranslator.hpp"

#include "ArgumentParser.hpp"
#include "StringUtils.hpp"

#include <cctype>
#include <string>
#include <utility>
#include <vector>

namespace {

    class BuiltinTranslatorImpl {
    public:
        std::string translate(std::string text);

    private:
        static bool is_identifier_byte(unsigned char ch);

        static bool has_identifier_byte_before(const std::string &text, std::size_t pos);

        static bool has_identifier_byte_after(const std::string &text, std::size_t pos, std::size_t length);

        static void replace_zero_arity_builtin(std::string &text, const std::string &from, const std::string &to);

        static void replace_math_function_name(std::string &text, const std::string &from, const std::string &to);

        static void translate_math_functions(std::string &text);

        static std::string translate_math_expression(std::string expression);

        static std::string join_goals_with_comma(const std::vector<std::string> &goals);

        std::string translate_output_call(const std::vector<std::string> &args);

        std::string translate_builtin_call(const std::string &name, const std::vector<std::string> &args);

        std::string translate_predicate_with_arguments(std::string text, const std::string &predicate_name);

        std::string make_runtime_call(const std::string &name, const std::vector<std::string> &args);
    };

    bool BuiltinTranslatorImpl::is_identifier_byte(unsigned char ch) {
        return std::isalnum(ch) || ch == '_' || ch >= 128;
    }

    bool BuiltinTranslatorImpl::has_identifier_byte_before(const std::string &text, std::size_t pos) {
        return pos > 0 && is_identifier_byte(static_cast<unsigned char>(text[pos - 1]));
    }

    bool BuiltinTranslatorImpl::has_identifier_byte_after(const std::string &text, std::size_t pos, std::size_t length) {
        const std::size_t next_pos = pos + length;
        return next_pos < text.size() && is_identifier_byte(static_cast<unsigned char>(text[next_pos]));
    }

    void BuiltinTranslatorImpl::replace_zero_arity_builtin(std::string &text, const std::string &from, const std::string &to) {
        std::string result;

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

            const bool outside_quotes = !inside_double_quotes && !inside_single_quotes;

            if (outside_quotes &&
                text.compare(pos, from.size(), from) == 0 &&
                !has_identifier_byte_before(text, pos) &&
                !has_identifier_byte_after(text, pos, from.size())) {
                result += to;
                pos += from.size();
                continue;
            }

            result += ch;
            ++pos;
        }

        text = result;
    }

    void BuiltinTranslatorImpl::replace_math_function_name(std::string &text, const std::string &from, const std::string &to) {
        std::string result;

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

            const bool outside_quotes = !inside_double_quotes && !inside_single_quotes;
            const std::size_t next_pos = pos + from.size();

            if (outside_quotes &&
                text.compare(pos, from.size(), from) == 0 &&
                next_pos < text.size() &&
                text[next_pos] == '(' &&
                !has_identifier_byte_before(text, pos)) {
                result += to;
                pos += from.size();
                continue;
            }

            result += ch;
            ++pos;
        }

        text = result;
    }

    void BuiltinTranslatorImpl::translate_math_functions(std::string &text) {
        const std::vector<std::pair<std::string, std::string>> math_functions = {
                {"ABS", "abs"},
                {"SQRT", "sqrt"},
                {"EXP", "exp"},
                {"SIN", "sin"},
                {"COS", "cos"},
                {"TAN", "tan"}
        };

        for (const auto &[from, to] : math_functions) {
            replace_math_function_name(text, from, to);
        }
    }

    std::string BuiltinTranslatorImpl::translate_math_expression(std::string expression) {
        translate_math_functions(expression);
        return expression;
    }

    std::string BuiltinTranslatorImpl::join_goals_with_comma(const std::vector<std::string> &goals) {
        std::string result;

        for (std::size_t i = 0; i < goals.size(); ++i) {
            if (i > 0) {
                result += ",";
            }

            result += goals[i];
        }

        return result;
    }

    std::string BuiltinTranslatorImpl::translate_output_call(const std::vector<std::string> &args) {
        std::vector<std::string> goals;

        for (const std::string &arg : args) {
            goals.push_back("write(" + translate(arg) + ")");
        }

        return join_goals_with_comma(goals);
    }

    std::string BuiltinTranslatorImpl::make_runtime_call(const std::string &name, const std::vector<std::string> &args) {
        std::string result = name + "(";

        for (std::size_t i = 0; i < args.size(); ++i) {
            if (i > 0) {
                result += ",";
            }

            result += translate(args[i]);
        }

        result += ")";
        return result;
    }

    std::string BuiltinTranslatorImpl::translate_builtin_call(const std::string &name, const std::vector<std::string> &args) {
        if (name == "БОЛЬШЕ" && args.size() == 2) {
            return translate(args[0]) + " > " + translate(args[1]);
        }

        if (name == "МЕНЬШЕ" && args.size() == 2) {
            return translate(args[0]) + " < " + translate(args[1]);
        }

        if (name == "РАВНО" && args.size() == 2) {
            if (is_hash_expression(args[1])) {
                return translate(args[0]) + " is " + translate_math_expression(remove_hash_expression_marks(args[1]));
            }

            return translate(args[0]) + " = " + translate(args[1]);
        }

        if (name == "ВВОДЦЕЛ" && args.size() == 1) {
            return "read_integer(" + translate(args[0]) + ")";
        }

        if (name == "ВВОДВЕЩ" && args.size() == 1) {
            return "read_number(" + translate(args[0]) + ")";
        }

        if (name == "ВЫВОД" && !args.empty()) {
            return translate_output_call(args);
        }

        if (name == "ВЫП" && args.size() == 1) {
            return "call(" + translate(args[0]) + ")";
        }

        if (name == "НЕ" && args.size() == 1) {
            return "\\+(" + translate(args[0]) + ")";
        }

        if (name == "ИЛИ" && args.size() == 2) {
            return "(" + translate(args[0]) + " ; " + translate(args[1]) + ")";
        }

        if (name == "И" && args.size() == 2) {
            return "(" + translate(args[0]) + " , " + translate(args[1]) + ")";
        }

        if (name == "ЦЕЛ" && args.size() == 1) {
            return "integer(" + translate(args[0]) + ")";
        }

        if (name == "ВЕЩ" && args.size() == 1) {
            return "float(" + translate(args[0]) + ")";
        }

        if (name == "СЛОЖЕНИЕ" && args.size() == 3) {
            return make_runtime_call("pld_add", args);
        }

        if (name == "ВЫЧИТАНИЕ" && args.size() == 3) {
            return make_runtime_call("pld_sub", args);
        }

        if (name == "УМНОЖЕНИЕ" && args.size() == 3) {
            return make_runtime_call("pld_mul", args);
        }

        if (name == "ДЕЛЕНИЕ" && args.size() == 3) {
            return make_runtime_call("pld_div", args);
        }

        if (name == "ЦЕЛДЕЛ" && args.size() == 3) {
            return make_runtime_call("pld_int_div", args);
        }

        if (name == "ОСТАТОК" && args.size() == 3) {
            return make_runtime_call("pld_mod", args);
        }

        if (name == "СПИСОК" && args.size() == 1) {
            return make_runtime_call("pld_list", args);
        }

        if (name == "СИМВ" && args.size() == 1) {
            return make_runtime_call("pld_symbol", args);
        }

        if (name == "БУКВА" && args.size() == 1) {
            return make_runtime_call("pld_letter", args);
        }

        if (name == "ЦИФРА" && args.size() == 1) {
            return make_runtime_call("pld_digit", args);
        }

        if (name == "ПЕР" && args.size() == 2) {
            return make_runtime_call("pld_first", args);
        }

        if (name == "ХВОСТ" && args.size() == 2) {
            return make_runtime_call("pld_tail", args);
        }

        if (name == "ДЛИНА" && args.size() == 2) {
            return make_runtime_call("pld_length", args);
        }

        if (name == "СЦЕП" && args.size() == 3) {
            return make_runtime_call("pld_concat", args);
        }

        if (name == "СТРЦЕЛ" && args.size() == 2) {
            return make_runtime_call("pld_string_to_integer", args);
        }

        if (name == "СТРВЕЩ" && args.size() == 2) {
            return make_runtime_call("pld_string_to_float", args);
        }

        if (name == "СТРСПИС" && args.size() == 2) {
            return make_runtime_call("pld_string_to_list", args);
        }

        if (name == "ТЕРМ" && args.size() == 1) {
            return make_runtime_call("pld_term", args);
        }

        if (name == "ДОБ" && args.size() == 1) {
            return make_runtime_call("pld_assert", args);
        }

        if (name == "УДАЛЕНИЕ" && args.size() == 1) {
            return make_runtime_call("pld_retract", args);
        }

        if (name == "ПРЕДЛ" && args.size() == 2) {
            return make_runtime_call("pld_clause", args);
        }

        if (name == "СКОЛЬКО" && args.size() == 2) {
            return make_runtime_call("pld_count", args);
        }

        return "";
    }

    std::string BuiltinTranslatorImpl::translate_predicate_with_arguments(std::string text, const std::string &predicate_name) {
        std::size_t pos = 0;

        while ((pos = text.find(predicate_name + "(", pos)) != std::string::npos) {
            const std::size_t open_paren_pos = pos + predicate_name.size();
            std::size_t current_pos = open_paren_pos + 1;

            int depth = 1;
            bool inside_double_quotes = false;
            bool inside_single_quotes = false;
            bool inside_hash_expression = false;

            while (current_pos < text.size() && depth > 0) {
                const char ch = text[current_pos];

                if (ch == '"' && !inside_single_quotes && !inside_hash_expression) {
                    inside_double_quotes = !inside_double_quotes;
                } else if (ch == '\'' && !inside_double_quotes && !inside_hash_expression) {
                    inside_single_quotes = !inside_single_quotes;
                } else if (ch == '#' && !inside_double_quotes && !inside_single_quotes) {
                    inside_hash_expression = !inside_hash_expression;
                } else if (ch == '(' && !inside_double_quotes && !inside_single_quotes && !inside_hash_expression) {
                    ++depth;
                } else if (ch == ')' && !inside_double_quotes && !inside_single_quotes && !inside_hash_expression) {
                    --depth;
                }

                ++current_pos;
            }

            if (depth != 0) {
                break;
            }

            const std::size_t close_paren_pos = current_pos - 1;
            const std::string arguments_text = text.substr(open_paren_pos + 1, close_paren_pos - open_paren_pos - 1);
            const std::vector<std::string> args = split_top_level_arguments(arguments_text);

            const std::string translated_call = translate_builtin_call(predicate_name, args);
            if (translated_call.empty()) {
                pos = current_pos;
                continue;
            }

            text.replace(pos, close_paren_pos - pos + 1, translated_call);
            pos += translated_call.size();
        }

        return text;
    }

    std::string BuiltinTranslatorImpl::translate(std::string text) {
        const std::vector<std::string> predicates_with_arguments = {
                "БОЛЬШЕ",
                "МЕНЬШЕ",
                "РАВНО",

                "ВВОДЦЕЛ",
                "ВВОДВЕЩ",
                "ВЫВОД",

                "ВЫП",
                "НЕ",
                "ИЛИ",
                "И",

                "ЦЕЛ",
                "ВЕЩ",

                "СЛОЖЕНИЕ",
                "ВЫЧИТАНИЕ",
                "УМНОЖЕНИЕ",
                "ДЕЛЕНИЕ",
                "ЦЕЛДЕЛ",
                "ОСТАТОК",

                "СПИСОК",
                "СИМВ",
                "БУКВА",
                "ЦИФРА",

                "ПЕР",
                "ХВОСТ",
                "ДЛИНА",

                "СЦЕП",
                "СТРЦЕЛ",
                "СТРВЕЩ",
                "СТРСПИС",

                "ТЕРМ",
                "ДОБ",
                "УДАЛЕНИЕ",
                "ПРЕДЛ",
                "СКОЛЬКО"
        };

        for (const std::string &predicate_name : predicates_with_arguments) {
            text = translate_predicate_with_arguments(text, predicate_name);
        }

        const std::vector<std::pair<std::string, std::string>> zero_arity_predicates = {
                {"ЛОЖЬ", "fail"},
                {"ПС", "nl"}
        };

        for (const auto &[from, to] : zero_arity_predicates) {
            replace_zero_arity_builtin(text, from, to);
        }

        translate_math_functions(text);

        return text;
    }

}

bool is_hash_expression(const std::string &text) {
    return text.size() >= 2 && text.front() == '#' && text.back() == '#';
}

std::string remove_hash_expression_marks(const std::string &text) {
    if (!is_hash_expression(text)) {
        return text;
    }

    return text.substr(1, text.size() - 2);
}

std::string translate_builtins(std::string text) {
    BuiltinTranslatorImpl translator;
    return translator.translate(text);
}