#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "parser.h"

int evalueaza_nod_ast(NodAst *nod);
int ruleaza_linie(NodAst *nod);
void ruleaza_program();

#endif // INTERPRETER_H
