#include "etat.h"
#include "parseur.h"

// Default GOTO on E: this state has no E-transition in the table → error.
void Etat::retourE(Parseur* p) {
    p->erreur();
}
