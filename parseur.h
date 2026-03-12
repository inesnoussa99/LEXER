#pragma once

#include <stack>
#include "etat.h"
#include "lexer.h"

/**
 * LALR(1) parser / evaluator for arithmetic expressions.
 *
 * Grammar (conflict-resolved):
 *   1) E' -> E
 *   2) E  -> E + E   (left-associative)
 *   3) E  -> E * E   (left-associative, higher priority than +)
 *   4) E  -> ( E )
 *   5) E  -> val
 *
 * The parser simultaneously evaluates the expression while parsing it.
 */
class Parseur {
public:
    explicit Parseur(Lexer* l);
    ~Parseur();

    /** Run the parser and return the evaluated integer result. */
    int run();

    // ── Actions called by concrete Etat subclasses ──────────────────────────

    /** Shift: consume current token, push value val, transition to state next. */
    void shift(Etat* next, int val = 0);

    /** GOTO after a reduction: push state next (value pushed separately). */
    void gotoE(Etat* next);

    /** Reduce by rule number (2-5). Pops the RHS states/values, computes
     *  the semantic value, calls retourE() on the new top state, then
     *  pushes the computed value. */
    void reduce(int rule);

    /** Accept: the input is syntactically correct; record the result. */
    void accepter();

    /** Signal a syntax error and stop. */
    void erreur();

    /** Peek at the top of the state stack. */
    Etat* topEtat();

private:
    std::stack<Etat*> pileEtats;   // state stack
    std::stack<int>   pileValeurs; // semantic value stack (mirrors state stack)
    Lexer*            lexer;
    bool              accepted;
    bool              errorOccurred;
    int               result;
};
