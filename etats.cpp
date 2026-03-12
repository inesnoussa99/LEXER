/* etats.cpp
 *
 * Implementations of all 10 LALR(1) states.
 * All EtatN classes are fully defined here, so `new EtatX()` is legal.
 *
 * LALR(1) parse table (after conflict resolution):
 *
 *  State | val  |  +   |  *   |  (   |  )    |  $     | GOTO(E)
 *  ------+------+------+------+------+-------+--------+--------
 *    0   |  d3  |      |      |  d2  |       |        |   1
 *    1   |      |  d4  |  d5  |      |       | accept |
 *    2   |  d3  |      |      |  d2  |       |        |   6
 *    3   |  r5  |  r5  |  r5  |      |  r5   |  r5    |
 *    4   |  d3  |      |      |  d2  |       |        |   7
 *    5   |  d3  |      |      |  d2  |       |        |   8
 *    6   |      |  d4  |  d5  |      |  d9   |        |
 *    7   |      |  r2  |  d5  |      |  r2   |  r2    |
 *    8   |      |  r3  |  r3  |      |  r3   |  r3    |
 *    9   |      |  r4  |  r4  |      |  r4   |  r4    |
 *
 * Conflict resolution:
 *   State 7, +  : d4 vs r2  -> r2  (left-associativity of +)
 *   State 7, *  : d5 vs r2  -> d5  (* has higher priority than +)
 *   State 8, +  : d4 vs r3  -> r3  (* has higher priority than +)
 *   State 8, *  : d5 vs r3  -> r3  (left-associativity of *)
 */

#include "etats.h"
#include "parseur.h"

// ── State 0 ───────────────────────────────────────────────────────────────────
// Reads the start of an expression.
void Etat0::transition(Parseur* p, Symbole* s) {
    switch (int(*s)) {
        case INT:     p->shift(new Etat3(), s->getValeur()); break;
        case OPENPAR: p->shift(new Etat2(), 0);              break;
        default:      p->erreur();                           break;
    }
}
void Etat0::retourE(Parseur* p) { p->gotoE(new Etat1()); }

// ── State 1 ───────────────────────────────────────────────────────────────────
// Top-level expression parsed; accepts on $ or shifts operator.
void Etat1::transition(Parseur* p, Symbole* s) {
    switch (int(*s)) {
        case PLUS: p->shift(new Etat4(), 0); break;
        case MULT: p->shift(new Etat5(), 0); break;
        case FIN:  p->accepter();             break;
        default:   p->erreur();               break;
    }
}

// ── State 2 ───────────────────────────────────────────────────────────────────
// Inside a '('; reads the inner expression.
void Etat2::transition(Parseur* p, Symbole* s) {
    switch (int(*s)) {
        case INT:     p->shift(new Etat3(), s->getValeur()); break;
        case OPENPAR: p->shift(new Etat2(), 0);              break;
        default:      p->erreur();                           break;
    }
}
void Etat2::retourE(Parseur* p) { p->gotoE(new Etat6()); }

// ── State 3 ───────────────────────────────────────────────────────────────────
// E -> val  (reduce r5)
void Etat3::transition(Parseur* p, Symbole* s) {
    switch (int(*s)) {
        case PLUS: case MULT: case CLOSEPAR: case FIN:
            p->reduce(5); break;
        default:
            p->erreur(); break;
    }
}

// ── State 4 ───────────────────────────────────────────────────────────────────
// Just shifted '+'; read right-hand side.
void Etat4::transition(Parseur* p, Symbole* s) {
    switch (int(*s)) {
        case INT:     p->shift(new Etat3(), s->getValeur()); break;
        case OPENPAR: p->shift(new Etat2(), 0);              break;
        default:      p->erreur();                           break;
    }
}
void Etat4::retourE(Parseur* p) { p->gotoE(new Etat7()); }

// ── State 5 ───────────────────────────────────────────────────────────────────
// Just shifted '*'; read right-hand side.
void Etat5::transition(Parseur* p, Symbole* s) {
    switch (int(*s)) {
        case INT:     p->shift(new Etat3(), s->getValeur()); break;
        case OPENPAR: p->shift(new Etat2(), 0);              break;
        default:      p->erreur();                           break;
    }
}
void Etat5::retourE(Parseur* p) { p->gotoE(new Etat8()); }

// ── State 6 ───────────────────────────────────────────────────────────────────
// Inside parentheses; expression complete, expects operator or ')'.
void Etat6::transition(Parseur* p, Symbole* s) {
    switch (int(*s)) {
        case PLUS:     p->shift(new Etat4(), 0); break;
        case MULT:     p->shift(new Etat5(), 0); break;
        case CLOSEPAR: p->shift(new Etat9(), 0); break;
        default:       p->erreur();               break;
    }
}

// ── State 7 ───────────────────────────────────────────────────────────────────
// Seen E + E.
//   '+'  -> r2  (left-associativity of +: reduce before shifting another +)
//   '*'  -> d5  (* has higher priority: shift before reducing)
//   ')' or '$' -> r2
void Etat7::transition(Parseur* p, Symbole* s) {
    switch (int(*s)) {
        case PLUS:     p->reduce(2);             break;
        case MULT:     p->shift(new Etat5(), 0); break;
        case CLOSEPAR: p->reduce(2);             break;
        case FIN:      p->reduce(2);             break;
        default:       p->erreur();               break;
    }
}

// ── State 8 ───────────────────────────────────────────────────────────────────
// Seen E * E.
//   '+'  -> r3  (* has higher priority than +: reduce now)
//   '*'  -> r3  (left-associativity of *: reduce before shifting another *)
//   ')' or '$' -> r3
void Etat8::transition(Parseur* p, Symbole* s) {
    switch (int(*s)) {
        case PLUS: case MULT: case CLOSEPAR: case FIN:
            p->reduce(3); break;
        default:
            p->erreur(); break;
    }
}

// ── State 9 ───────────────────────────────────────────────────────────────────
// Seen ( E ).  Reduce by rule 4 on any follow symbol.
void Etat9::transition(Parseur* p, Symbole* s) {
    switch (int(*s)) {
        case PLUS: case MULT: case CLOSEPAR: case FIN:
            p->reduce(4); break;
        default:
            p->erreur(); break;
    }
}
