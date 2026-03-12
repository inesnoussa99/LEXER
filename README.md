# TP Compilation — Analyseur LALR(1) avec évaluation arithmétique

## Description

Ce projet implémente un **analyseur syntaxique ascendant LALR(1)** pour des expressions arithmétiques, en utilisant le **design pattern State**. L'analyseur évalue simultanément l'expression pendant l'analyse et retourne la valeur calculée.

La grammaire de départ (ambiguë) est :

```
1) E' → E
2) E  → E + E
3) E  → E * E
4) E  → ( E )
5) E  → val
```

Les conflits sont résolus par :
- **Associativité gauche** de `+` : conflit d4/r2 en état 7 → r2
- **Associativité gauche** de `*` : conflit d5/r3 en état 8 → r3
- **Priorité de `*` sur `+`** : conflit d5/r2 en état 7 → d5 ; conflit d4/r3 en état 8 → r3

---

## Structure des fichiers

```
.
├── symbole.h / symbole.cpp   # Tokens : Symbole (base) et Entier (valeur entière)
├── lexer.h   / lexer.cpp     # Analyseur lexical
├── etat.h    / etat.cpp      # Classe abstraite Etat (design pattern State)
├── etats.h   / etats.cpp     # Les 10 états concrets Etat0 … Etat9
├── parseur.h / parseur.cpp   # Automate LALR : gestion des piles et des actions
└── main.cpp                  # Point d'entrée et jeux de tests
```

---

## Table LALR(1) implémentée

| État | val | + | * | ( | ) | $ | GOTO(E) |
|------|-----|---|---|---|---|---|---------|
| 0 | d3 | | | d2 | | | 1 |
| 1 | | d4 | d5 | | | **accepter** | |
| 2 | d3 | | | d2 | | | 6 |
| 3 | r5 | r5 | r5 | | r5 | r5 | |
| 4 | d3 | | | d2 | | | 7 |
| 5 | d3 | | | d2 | | | 8 |
| 6 | | d4 | d5 | | d9 | | |
| 7 | | **r2** | **d5** | | r2 | r2 | |
| 8 | | **r3** | **r3** | | r3 | r3 | |
| 9 | | r4 | r4 | | r4 | r4 | |

> **États 7 et 8** : les cases en gras correspondent aux conflits résolus.

---

## Architecture — Design Pattern State

### Classe abstraite `Etat`

```cpp
class Etat {
public:
    virtual void transition(Parseur* p, Symbole* s) = 0;
    virtual void retourE(Parseur* p);   // GOTO sur E après réduction
};
```

Chaque état concret (`Etat0` à `Etat9`) implémente :
- **`transition(p, s)`** — consulte le symbole courant et appelle `p->shift()`, `p->reduce()` ou `p->accepter()` selon la table.
- **`retourE(p)`** — effectue le GOTO sur le non-terminal `E` après une réduction (uniquement les états qui ont une entrée dans la colonne `GOTO(E)`).

### Classe `Parseur`

Le `Parseur` maintient deux piles synchronisées :

| Pile | Contenu |
|------|---------|
| `pileEtats` | États de l'automate (pointeurs vers `Etat`) |
| `pileValeurs` | Valeurs sémantiques entières (résultats intermédiaires) |

Les actions disponibles :

```cpp
void shift(Etat* next, int val);   // Consomme le token, empile état + valeur
void reduce(int rule);             // Dépile la règle, calcule la valeur, appelle retourE()
void gotoE(Etat* next);            // Empile l'état destination après un GOTO
void accepter();                   // Fin de l'analyse, récupère le résultat
void erreur();                     // Erreur syntaxique
```

### Évaluation sémantique

Le calcul est effectué **directement dans `reduce()`**, au moment de la réduction :

```
r2 : E → E + E  →  val = e1 + e2
r3 : E → E * E  →  val = e1 * e2
r4 : E → ( E )  →  val = e
r5 : E → val    →  val = valeur du token
```

---

## Compilation

```bash
g++ -std=c++17 -o parser \
    symbole.cpp lexer.cpp etat.cpp etats.cpp parseur.cpp main.cpp
```

---

## Utilisation

```bash
./parser
```

Pour tester une expression personnalisée, modifier `main.cpp` :

```cpp
tester("3+5*2");   // affiche : Resultat : 13
```

---

## Exemples de résultats

| Expression | Calcul | Résultat |
|-----------|--------|----------|
| `1+34*123` | 1 + (34 × 123) | **4183** |
| `(1+34)*123` | 35 × 123 | **4305** |
| `2+3*4` | 2 + 12 | **14** |
| `2*3+4` | 6 + 4 | **10** |
| `1+2+3` | (1+2)+3 | **6** |
| `2*3*4` | (2×3)×4 | **24** |
| `(2+3)*(4+5)` | 5 × 9 | **45** |
| `1+2*3+4*5` | 1+6+20 | **27** |

---

## Dépendances

- Compilateur C++17 (`g++` ou `clang++`)
