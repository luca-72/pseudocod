#include "../include/lexer.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <string>
#include <vector>

const std::vector<std::string> cuvinte_cheie = {
    "citeste",          "afiseaza",      "daca",         "cat_timp",
    "pentru",           "executa",       "continua",     "opreste",
    "altfel",           "atunci",        "sfarsit_daca", "sfarsit_pentru",
    "sfarsit_cat_timp", "sfarsit_altfel"}; // to do :
                                           // completat!

const std::string operatori_aritmetici = "+*-:%"; // to do
const std::string operatori_logici = "&|^";
const std::string operatori_comparativi = "!=<>";
const std::string separatori = ",;";

const std::string operatori_aritmetici_grad2 = "*:%";

std::vector<Token> tokenizeaza(std::string linie) {

  int i = 0, j;
  std::vector<Token> sol;
  std::string variabila, expresie, s, s2;

  while (i < linie.size()) {

    Token t;

    while (i < linie.size() &&
           (linie[i] == ' ' || int(linie[i]) == 9)) // 9 e tab
      i++;                                          // sterge spatiile
    if (i >= linie.size())
      break;

    if (std::isalpha(linie[i])) {

      s.clear();
      while (i < linie.size() && (std::isalnum(linie[i]) || linie[i] == '_')) {
        s.push_back(linie[i]);
        i++;
      }

      if (std::find(cuvinte_cheie.begin(), cuvinte_cheie.end(), s) !=
          cuvinte_cheie.end()) {
        // cuvant cheie
        t.tip = CUVANT_CHEIE;
        t.val = s;
      } else {
        // variabila
        t.tip = VARIABILA;
        t.val = s;
      }

      sol.push_back(t);
      continue;
    }

    if (std::isdigit(linie[i])) {

      s.clear();
      while (i < linie.size() && std::isdigit(linie[i])) {
        s.push_back(linie[i]);
        i++;
      }

      t.tip = NUMAR;
      t.val = s;
      sol.push_back(t);

      continue;
    }

    if (linie[i] == '[' || linie[i] == ']') {
      t.tip = PARANTEZA_DREAPTA;
      t.val = linie[i];
      sol.push_back(t);

      i++;
      continue;
    }

    if (i + 1 < linie.size() && linie[i] == '<' && linie[i + 1] == '-') {

      t.tip = ATRIBUIRE;
      t.val = "<-"; // nu ar trebui sa fie nevoie
      sol.push_back(t);

      i += 2;
      continue;
    }

    if (linie[i] == '(' || linie[i] == ')') {

      t.tip = PARANTEZA;
      t.val.clear();
      t.val.push_back(linie[i]);
      sol.push_back(t);

      i++;

      continue;
    }

    if (operatori_aritmetici.find(linie[i]) != std::string::npos) {

      t.tip = OPERATOR_ARITMETIC;
      t.val.clear();
      t.val.push_back(linie[i]);
      sol.push_back(t);

      i++;

      continue;
    }

    if (operatori_logici.find(linie[i]) != std::string::npos) {

      t.tip = OPERATOR_LOGIC;
      t.val.clear();
      t.val.push_back(linie[i]);
      sol.push_back(t);

      i++;

      continue;
    }

    if (operatori_comparativi.find(linie[i]) != std::string::npos) {

      // !! poate fi <= , doua caractere

      s.clear();
      s.push_back(linie[i]);

      if (i + 1 < linie.size() &&
          operatori_comparativi.find(linie[i + 1]) != std::string::npos) {
        s.push_back(linie[i + 1]);
        i++;
      }

      t.tip = OPERATOR_COMPARATIV;
      t.val = s;
      sol.push_back(t);

      i++;

      continue;
    }

    if (separatori.find(linie[i]) != std::string::npos) {

      t.tip = SEPARATOR;
      t.val.clear();
      t.val.push_back(linie[i]);
      sol.push_back(t);

      i++;

      continue;
    }

    if (i + 1 < linie.size() && linie[i] == '/' && linie[i + 1] == '/') {
      // restu e comentat
      break;
    }

    t.tip = UNKNOWN;
    t.val.clear();
    t.val.push_back(linie[i]);
    sol.push_back(t);
    i++;
  }

  return sol;
}

void afiseaza_tokenuri(std::vector<Token> vec) {

  std::cout << std::endl;
  for (Token e : vec)
    std::cout << e.tip << " " << e.val << std::endl;
  std::cout << std::endl;
}

