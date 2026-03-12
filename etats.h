#pragma once
#include "etat.h"
#include "symbole.h"

// Forward declarations (needed so parseur.h can reference these)
class Parseur;

/* All 10 concrete LALR(1) states — implementations in etats.cpp */

class Etat0 : public Etat {
public:
    void transition(Parseur* p, Symbole* s) override;
    void retourE(Parseur* p) override;
};
class Etat1 : public Etat {
public:
    void transition(Parseur* p, Symbole* s) override;
};
class Etat2 : public Etat {
public:
    void transition(Parseur* p, Symbole* s) override;
    void retourE(Parseur* p) override;
};
class Etat3 : public Etat {
public:
    void transition(Parseur* p, Symbole* s) override;
};
class Etat4 : public Etat {
public:
    void transition(Parseur* p, Symbole* s) override;
    void retourE(Parseur* p) override;
};
class Etat5 : public Etat {
public:
    void transition(Parseur* p, Symbole* s) override;
    void retourE(Parseur* p) override;
};
class Etat6 : public Etat {
public:
    void transition(Parseur* p, Symbole* s) override;
};
class Etat7 : public Etat {
public:
    void transition(Parseur* p, Symbole* s) override;
};
class Etat8 : public Etat {
public:
    void transition(Parseur* p, Symbole* s) override;
};
class Etat9 : public Etat {
public:
    void transition(Parseur* p, Symbole* s) override;
};
