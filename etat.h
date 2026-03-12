#pragma once

// Forward declarations
class Parseur;
class Symbole;

/**
 * Abstract base class for LALR(1) parser states.
 * Implements the State design pattern.
 *
 * Each concrete subclass represents one state of the LALR(1) automaton
 * and knows how to handle each terminal symbol (shift/reduce/accept/error)
 * as well as the GOTO transition on non-terminal E after a reduction.
 */
class Etat {
public:
    virtual ~Etat() {}

    /**
     * Called when the automaton is in this state and sees terminal symbol s.
     * Dispatches to shift, reduce, accept, or error via the Parseur.
     */
    virtual void transition(Parseur* p, Symbole* s) = 0;

    /**
     * Called after a reduction when the automaton needs to perform a GOTO
     * on non-terminal E. Default behaviour: syntax error.
     */
    virtual void retourE(Parseur* p);
};
