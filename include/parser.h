#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"

class NodAst {
public:
  Token t;
  NodAst *stanga;
  NodAst *dreapta;
  NodAst *init;
  bool initializare_facuta; // pentru for-uri, daca intructiunea de initializare a avut loc
                            // (poor design, i know)

  NodAst(Token tok) {
    t = tok;
    stanga = nullptr;
    dreapta = nullptr;
    init = nullptr;
    initializare_facuta = false;
  }
  NodAst() {
    t = Token();
    stanga = nullptr;
    dreapta = nullptr;
    init = nullptr;
    initializare_facuta = false;
  }
};

class LinieCod {
public:
  NodAst *nod;     // linia de cod propriu-zisa
  LinieCod *next1; // urmatoarea linie de cod in mod normal
  LinieCod *next2; // urmatoare linie de cod in caz de esec (else, final de for, etc.)

  LinieCod() {
    nod = nullptr;
    next1 = nullptr;
    next2 = nullptr;
  }
  LinieCod(NodAst *x) {
    nod = x;
    next1 = nullptr;
    next2 = nullptr;
  }
};

NodAst *parseaza_linie(std::vector<Token> v, int ind);
void compileaza_program();
extern LinieCod *radacina;

#endif // PARSER_H
