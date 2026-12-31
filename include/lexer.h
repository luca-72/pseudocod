#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <vector>

enum TipToken {
  VARIABILA,
  NUMAR,
  PARANTEZA,
  CUVANT_CHEIE,
  OPERATOR_LOGIC,
  OPERATOR_COMPARATIV,
  OPERATOR_ARITMETIC,
  ATRIBUIRE, // <-
  SEPARATOR, // ,
  PARANTEZA_DREAPTA,
  ELEMENT_VECTOR,
  UNKNOWN
};

class Token {
public:
  TipToken tip; /// variabila, semn, numar, cuvant cheie
  std::string val;
  Token(TipToken s1, std::string s2) {
    tip = s1;
    val = s2;
  }
  Token() {
    tip = UNKNOWN;
    val = "UNKNOWN";
  }
};

std::vector<Token> tokenizeaza(std::string linie);

#endif // LEXER_H
