#include "RuntimeLibraryGenerator.hpp"

std::string generate_runtime_library() {
    return R"PROLOG(
% ===== Prolog-D runtime library =====

pld_add(A, B, Result):-
    Result is A + B.

pld_sub(A, B, Result):-
    Result is A - B.

pld_mul(A, B, Result):-
    Result is A * B.

pld_div(A, B, Result):-
    Result is A / B.

pld_int_div(A, B, Result):-
    Result is A // B.

pld_mod(A, B, Result):-
    Result is A mod B.

pld_list([]).
pld_list([_|Tail]):-
    pld_list(Tail).

pld_symbol(Value):-
    atom(Value).

pld_char(Value):-
    atom(Value),
    atom_codes(Value, Codes),
    length(Codes, 1).

pld_digit(Value):-
    pld_char(Value),
    atom_codes(Value, [Code]),
    Code >= 48,
    Code =< 57.

pld_letter(Value):-
    pld_char(Value),
    atom_codes(Value, [Code]),
    (
        (Code >= 65, Code =< 90);
        (Code >= 97, Code =< 122)
    ).

pld_first([Head|_], Head).

pld_tail([_|Tail], Tail).

pld_length(Value, Length):-
    pld_list(Value),
    length(Value, Length).

pld_length(Value, Length):-
    atom(Value),
    atom_codes(Value, Codes),
    length(Codes, Length).

pld_concat(A, B, Result):-
    atom(A),
    atom(B),
    atom_concat(A, B, Result).

pld_concat(A, B, Result):-
    pld_list(A),
    pld_list(B),
    append(A, B, Result).

pld_string_to_integer(String, Number):-
    atom_codes(String, Codes),
    number_codes(Number, Codes),
    integer(Number).

pld_string_to_float(String, Number):-
    atom_codes(String, Codes),
    number_codes(Number, Codes),
    float(Number).

pld_string_to_list(String, List):-
    atom_codes(String, List).

pld_term(Value):-
    nonvar(Value).

pld_assert(Term):-
    assertz(Term).

pld_retract(Term):-
    retract(Term).

pld_clause(Head, Body):-
    clause(Head, Body).

pld_count(Goal, Count):-
    findall(_, call(Goal), Solutions),
    length(Solutions, Count).

% ===== End of Prolog-D runtime library =====

)PROLOG";
}