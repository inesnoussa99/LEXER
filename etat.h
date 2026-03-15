#pragma once


class Parseur;
class Symbole;


class Etat {
public:
    virtual ~Etat() {}

    virtual void transition(Parseur* p, Symbole* s) = 0;
    virtual void retourE(Parseur* p);
};
