#include "../include/interpreter.h"

#include <cstdlib>
#include <iostream>
#include <map>
#include <string>

std::map<std::string, int> variabile;
std::map<std::string, std::map<int, int>> vectori;

int evalueaza_nod_ast(NodAst *nod) {

  if (nod == nullptr)
    return 0;

  Token curent = nod->t;

  if (curent.tip == NUMAR)
    return std::stoi(nod->t.val);

  if (curent.tip == VARIABILA)
    return variabile[nod->t.val];

  if (curent.tip == ELEMENT_VECTOR)
    return vectori[curent.val][evalueaza_nod_ast(nod->stanga)];

  if (curent.tip == OPERATOR_LOGIC) {

    if (curent.val == "&")
      return bool(evalueaza_nod_ast(nod->stanga) & evalueaza_nod_ast(nod->dreapta));
    if (curent.val == "|")
      return bool(evalueaza_nod_ast(nod->stanga) | evalueaza_nod_ast(nod->dreapta));
    if (curent.val == "^")
      return bool(evalueaza_nod_ast(nod->stanga) ^ evalueaza_nod_ast(nod->dreapta));
  }

  if (curent.tip == OPERATOR_COMPARATIV) {

    if (curent.val == ">")
      return bool(evalueaza_nod_ast(nod->stanga) > evalueaza_nod_ast(nod->dreapta));
    if (curent.val == "<")
      return bool(evalueaza_nod_ast(nod->stanga) < evalueaza_nod_ast(nod->dreapta));
    if (curent.val == "=")
      return bool(evalueaza_nod_ast(nod->stanga) == evalueaza_nod_ast(nod->dreapta));
    if (curent.val == ">=")
      return bool(evalueaza_nod_ast(nod->stanga) >= evalueaza_nod_ast(nod->dreapta));
    if (curent.val == "<=")
      return bool(evalueaza_nod_ast(nod->stanga) <= evalueaza_nod_ast(nod->dreapta));
    if (curent.val == "!=")
      return bool(evalueaza_nod_ast(nod->stanga) != evalueaza_nod_ast(nod->dreapta));
  }

  if (curent.tip == OPERATOR_ARITMETIC) {

    if (curent.val == "+")
      return evalueaza_nod_ast(nod->stanga) + evalueaza_nod_ast(nod->dreapta);
    if (curent.val == "-")
      return evalueaza_nod_ast(nod->stanga) - evalueaza_nod_ast(nod->dreapta);
    if (curent.val == "*")
      return evalueaza_nod_ast(nod->stanga) * evalueaza_nod_ast(nod->dreapta);
    if (curent.val == ":") {
      if (evalueaza_nod_ast(nod->dreapta) == 0) {
        std::cerr << "eroare : impartire prin 0\n";
        exit(0);
      }
      return evalueaza_nod_ast(nod->stanga) / evalueaza_nod_ast(nod->dreapta);
    }
    if (curent.val == "%") {
      if (evalueaza_nod_ast(nod->dreapta) == 0) {
        std::cerr << "eroare : impartire prin 0\n";
        exit(0);
      }
      return evalueaza_nod_ast(nod->stanga) % evalueaza_nod_ast(nod->dreapta);
    }
  }

  std::cerr << "eroare : operatie necunoscuta\n";
  exit(0);

  return 0;
}

int &referinta(NodAst *nod) {
  if (nod->t.tip == ELEMENT_VECTOR)
    return vectori[nod->t.val][evalueaza_nod_ast(nod->stanga)];
  return variabile[nod->t.val];
}

int ruleaza_linie(NodAst *nod) {

  if (nod->t.tip == CUVANT_CHEIE) {

    if (nod->t.val == "citeste") {
      int val;
      std::cin >> val;
      referinta(nod->stanga) = val;
      return 0;
    }

    if (nod->t.val == "afiseaza") {
      int val = evalueaza_nod_ast(nod->stanga);
      std::cout << val << "\n";
      return 0;
    }

    if (nod->t.val == "daca") {
      int val = evalueaza_nod_ast(nod->stanga);
      if (val)
        return 0;
      else
        return 1;
    }

    if (nod->t.val == "pentru") {

      if (nod->initializare_facuta == 0) {
        ruleaza_linie(nod->init);
        nod->initializare_facuta = 1;
      }

      int val = evalueaza_nod_ast(nod->stanga);
      if (val) {
        // ruleaza_linie(nod->dreapta);
        return 0;
      } else {
        nod->initializare_facuta = 0;
        return 1;
      }
    }

    if (nod->t.val == "sfarsit_pentru") {
      ruleaza_linie(nod->init); // a treia instructiune din for, aia care se repeta
      return 0;
    }

    if (nod->t.val == "cat_timp") {
      int val = evalueaza_nod_ast(nod->stanga);
      if (val)
        return 0;
      else
        return 1;
    }

    if (nod->t.val == "opreste") {
      if (nod->init != nullptr)
        nod->init->initializare_facuta = 0;
      return 0;
    }

    if (nod->t.val == "continua") {
      if (nod->init != nullptr)
        ruleaza_linie(nod->init);
      return 0;
    }
  }

  if (nod->t.tip == ATRIBUIRE) {

    // variabila <- expresie aritmetica

    /*
    std::string var = nod->stanga->t.val;
    int val = evalueaza_nod_ast(nod->dreapta);
    variabile[var] = val;
    return 0;
    */

    int val = evalueaza_nod_ast(nod->dreapta);
    referinta(nod->stanga) = val;
    return 0;
  }

  return 0;
}

void afiseaza_variabile() {

  std::cout << std::endl;
  for (auto e : variabile)
    std::cout << e.first << " " << e.second << std::endl;
  std::cout << std::endl;
}

void ruleaza_program() {

  LinieCod *curent = radacina;

  int rezultat;

  while (curent != nullptr) {

    rezultat = ruleaza_linie(curent->nod);

    if (rezultat == 0)
      curent = curent->next1;
    else
      curent = curent->next2;
  }
}

int main() {

  compileaza_program();
  ruleaza_program();
}
