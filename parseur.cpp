#include "parseur.h"
#include "etats.h"
#include <iostream>
#include <stdexcept>

Parseur::Parseur(Lexer* l)
    : lexer(l), accepted(false), errorOccurred(false), result(0)
{
    // Push initial state 0 with a dummy semantic value
    pileEtats.push(new Etat0());
    pileValeurs.push(0);
}

Parseur::~Parseur() {
    while (!pileEtats.empty()) {
        delete pileEtats.top();
        pileEtats.pop();
    }
}

int Parseur::run() {
    while (!accepted && !errorOccurred) {
        Symbole* s = lexer->Consulter();
        topEtat()->transition(this, s);
    }
    if (accepted) return result;
    throw std::runtime_error("Erreur syntaxique");
}

// ── shift ────────────────────────────────────────────────────────────────────
// Consume the current token, push its semantic value, transition to next state.
void Parseur::shift(Etat* next, int val) {
    lexer->Avancer();        // consume token
    pileEtats.push(next);
    pileValeurs.push(val);
}

// ── gotoE ────────────────────────────────────────────────────────────────────
// Called by retourE() implementations after a reduction.
// Pushes only the state; parseur::reduce() pushes the semantic value afterwards.
void Parseur::gotoE(Etat* next) {
    pileEtats.push(next);
}

// ── reduce ───────────────────────────────────────────────────────────────────
// Pop the RHS of the production from both stacks, compute semantic value,
// ask the new top state to perform GOTO(E), then push the value.
void Parseur::reduce(int rule) {
    int val = 0;

    switch (rule) {
        case 2: {
            // E → E + E  (pop 3)
            int e2 = pileValeurs.top(); pileValeurs.pop(); delete pileEtats.top(); pileEtats.pop();
            /* + */        pileValeurs.pop(); delete pileEtats.top(); pileEtats.pop();
            int e1 = pileValeurs.top(); pileValeurs.pop(); delete pileEtats.top(); pileEtats.pop();
            val = e1 + e2;
            break;
        }
        case 3: {
            // E → E * E  (pop 3)
            int e2 = pileValeurs.top(); pileValeurs.pop(); delete pileEtats.top(); pileEtats.pop();
            /* * */        pileValeurs.pop(); delete pileEtats.top(); pileEtats.pop();
            int e1 = pileValeurs.top(); pileValeurs.pop(); delete pileEtats.top(); pileEtats.pop();
            val = e1 * e2;
            break;
        }
        case 4: {
            // E → ( E )  (pop 3)
            /* ) */        pileValeurs.pop(); delete pileEtats.top(); pileEtats.pop();
            int e = pileValeurs.top(); pileValeurs.pop(); delete pileEtats.top(); pileEtats.pop();
            /* ( */        pileValeurs.pop(); delete pileEtats.top(); pileEtats.pop();
            val = e;
            break;
        }
        case 5: {
            // E → val  (pop 1)
            val = pileValeurs.top(); pileValeurs.pop(); delete pileEtats.top(); pileEtats.pop();
            break;
        }
        default:
            erreur();
            return;
    }

    // GOTO(E): the current top state determines the destination
    topEtat()->retourE(this);   // pushes the goto state (no value)
    pileValeurs.push(val);      // push the computed semantic value
    // Note: no lexer->Avancer() — we do NOT consume input on a reduction
}

// ── accepter ─────────────────────────────────────────────────────────────────
void Parseur::accepter() {
    accepted = true;
    // The final value is on top of the value stack (below the initial dummy)
    // After rule 1 (E'→E), the E value sits just above the initial dummy.
    // We peek at pileValeurs: top is the E value pushed after the last reduction.
    result = pileValeurs.top();
}

// ── erreur ───────────────────────────────────────────────────────────────────
void Parseur::erreur() {
    errorOccurred = true;
    std::cerr << "Erreur syntaxique : symbole inattendu." << std::endl;
}

// ── topEtat ──────────────────────────────────────────────────────────────────
Etat* Parseur::topEtat() {
    return pileEtats.top();
}
