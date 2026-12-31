#include "../include/parser.h"

#include <climits>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stack>
#include <string>
#include <utility>
#include <vector>

const std::string operatori_aritmetici_grad1 = "+-";

bool contine(std::vector<Token> v, std::string s) {

  for (Token e : v)
    if (e.val == s)
      return true;
  return false;
}

bool este_expresie(std::vector<Token> v, int l, int r) {

  // trebuie sa contina numai variabile, numere, operatori aritmetici sau
  // paranteze

  if (l == r)
    return false; // empty

  for (int i = l; i < r; i++) {
    Token e = v[i];
    if (!(e.tip == VARIABILA || e.tip == NUMAR || e.tip == OPERATOR_LOGIC ||
          e.tip == OPERATOR_COMPARATIV || e.tip == OPERATOR_ARITMETIC ||
          e.tip == PARANTEZA || e.tip == PARANTEZA_DREAPTA))
      return false;
  }
  return true;
}

bool are_operator_aritmetic(std::vector<Token> v) {

  for (Token e : v)
    if (e.tip == OPERATOR_ARITMETIC)
      return true;
  return false;
}

std::stack<int> stiva;
bool parantezat(std::vector<Token> v, bool &corect) {

  // nu cred ca mai e folosita

  while (!stiva.empty())
    stiva.pop();

  corect = true;

  if (!(v.size() >= 2 && v[0].tip == PARANTEZA && v[0].val == "(" &&
        v[v.size() - 1].tip == PARANTEZA && v[v.size() - 1].val == ")")) {
    return false;
  }

  // verifica daca este ceva de genul (a+4-2*(2+1))
  for (int i = 0; i < v.size() - 1; i++) {

    if (v[i].tip == PARANTEZA) {

      if (v[i].val == "(")
        stiva.push(i);
      else {
        if (stiva.empty()) {
          // nu e corect parantezat
          corect = false;
          return true;
        }
        stiva.pop();
      }
    }
  }

  if (stiva.empty()) {
    corect = false;
    return true;
  }

  int varf = stiva.top();
  stiva.pop();

  if (stiva.empty() && varf == 0)
    return true;
  if (!stiva.empty()) {
    corect = false;
    return true;
  }
  return false;
}

void elimina_paranteze(std::vector<Token> &v) {

  if (v.empty())
    return;

  while (!stiva.empty())
    stiva.pop();

  for (int i = 0; i < v.size() - 1; i++) {

    Token e = v[i];

    if (e.tip == PARANTEZA) {
      if (e.val == "(") {
        stiva.push(i);
      } else {
        if (stiva.empty()) {
          std::cerr << "eroare : expresie parantezata gresit";
          exit(0);
        }
        stiva.pop();
      }
    }
  }

  if (v[v.size() - 1].val == ")") {
    if (stiva.empty()) {
      std::cerr << "eroare : expresie parantezata gresit";
      exit(0);
    }
    if (!stiva.empty() && stiva.top() == 0) {
      // are paranteze inutile la inceput si final
      v.erase(v.begin() + v.size() - 1);
      v.erase(v.begin());
    }
  }
}

NodAst *parseaza_expresie_aritmetica(std::vector<Token> v) {

  NodAst *sol;
  std::vector<Token> vaux;

  bool corect_parantezat = 1;
  bool exista_op = 0;

  elimina_paranteze(v);

  // luam operatorul cel mai putin semnificant si impartim in functie de el (la
  // stanga si dreapa)

  int i, poz, grad, mini, j, nrd;

  grad = 0; // gradul de indentare in paranteze
  mini = INT_MAX;

  for (i = v.size() - 1; i >= 0; i--) {

    if (v[i].tip == OPERATOR_ARITMETIC) {
      if (grad == 0)
        exista_op = true;

      if (operatori_aritmetici_grad1.find(v[i].val) != std::string::npos) {
        // + sau -, grad
        if (grad == 0) {
          // trb verificat grad==0 pt cazul (a+b)*c
          if (mini > grad) {
            mini = grad;
            poz = i;
          }
        }
      } else {
        // * sau :, grad+1
        if (grad == 0) {
          if (mini > grad + 1) {
            mini = grad + 1;
            poz = i;
          }
        }
      }
    }

    if (v[i].tip == PARANTEZA_DREAPTA) {
      if (v[i].val == "[")
        grad++;
      else
        grad--;
    }

    if (v[i].tip == PARANTEZA) {

      if (v[i].val == "(")
        grad++;
      else
        grad--;
    }
  }

  if (grad != 0) {
    std::cerr << "eroare paranteze\n";
    exit(0);
  }

  if (exista_op == false) {

    if (v.size() >= 4 && v[0].tip == VARIABILA && v[1].val == "[" &&
        v.back().val == "]") {
      // element std::vector

      sol = new NodAst(Token(ELEMENT_VECTOR, v[0].val));

      std::vector<Token> index(v.begin() + 2, v.end() - 1);

      sol->stanga = parseaza_expresie_aritmetica(index);
      return sol;
    }

    if (v.size() == 1 && (v[0].tip == VARIABILA || v[0].tip == NUMAR)) {
      sol = new NodAst(v[0]);
      return sol;
    } else {
      std::cerr << "eroare : expresie aritmetica incorecta\n";
      exit(0);
    }
  }

  /// impartim in funtie de poz
  sol = new NodAst();
  sol->t = v[poz]; // operatorul

  vaux.clear();
  for (i = 0; i < poz; i++)
    vaux.push_back(v[i]);
  sol->stanga = parseaza_expresie_aritmetica(vaux);

  vaux.clear();
  for (i = poz + 1; i < v.size(); i++)
    vaux.push_back(v[i]);
  sol->dreapta = parseaza_expresie_aritmetica(vaux);

  return sol;
}

NodAst *parseaza_expresie_comparativa(std::vector<Token> v) {

  // un sigur operator comparativ!

  NodAst *sol = new NodAst;
  Token op_comp;
  std::vector<Token> l, r;

  if (v.empty()) {
    std::cerr << "eroare evaluare expresie comparativa : expresie goala\n";
    exit(0);
  }

  elimina_paranteze(v);

  if (v.empty()) {
    std::cerr << "eroare evaluare expresie comparativa : expresie goala\n";
    exit(0);
  }

  if (v[v.size() - 1].val == ")") {
    if (stiva.empty()) {
      std::cerr << "eroare : expresie parantezata gresit";
      exit(0);
    }
    if (!stiva.empty() && stiva.top() == 0) {
      // are paranteze inutile la inceput si final
      v.erase(v.begin() + v.size() - 1);
      v.erase(v.begin());
    }
  }

  bool h = 0;

  for (Token e : v) {

    if (e.tip == OPERATOR_COMPARATIV) {
      if (h) {
        std::cerr << "eroare : mai multi operatori comparativi intr-o expresie\n";
        exit(0);
      }
      h = 1;
      op_comp = e;
      continue;
    }

    if (!h)
      l.push_back(e);
    else
      r.push_back(e);
  }

  sol->t = op_comp;
  sol->stanga = parseaza_expresie_aritmetica(l);
  sol->dreapta = parseaza_expresie_aritmetica(r);

  if (l.empty())
    sol->stanga = nullptr;
  if (r.empty())
    sol->dreapta = nullptr;

  return sol;
}

NodAst *parseaza_expresie_logica(std::vector<Token> v) {

  if (v.empty()) {
    std::cerr << "eroare : expresie logica goala (nu stiu exact cum)\n";
    exit(0);
  }

  /*
      analog cu parseaza_expresie_aritmetica
      luam cel mai putin semnificativ operator logic

      practic sunt mai multe expresii comparative legate prin operatori logici
  */

  int grad = 0; // grad parantezare

  std::stack<int> stiva;

  NodAst *sol = new NodAst;

  elimina_paranteze(v);

  if (v.empty()) {
    std::cerr << "eroare evaluare expresie logica : expresie goala\n";
    exit(0);
  }

  // luam operatorul cel mai putin semnificativ in ordinea (&, ^, |)

  grad = 0;
  int poz = v.size() - 1; // daca nu e niciun operator logic
  int ord, ordmax = -1;
  Token op;
  std::vector<Token> l, r;
  bool exista_op_logic = 0;

  for (int i = v.size() - 1; i >= 0; i--) {

    Token e = v[i];

    if (e.tip == PARANTEZA) {
      if (e.val == "(")
        grad++;
      else
        grad--;
      continue;
    }

    if (e.tip == OPERATOR_LOGIC && grad == 0) {
      exista_op_logic = true;
      // if(grad > 0)
      //     continue;

      if (e.val == "&")
        ord = 0;
      if (e.val == "^")
        ord = 1;
      if (e.val == "|")
        ord = 2;
      if (ord > ordmax) {
        // cel mai din dreapta
        ordmax = ord;
        poz = i;
        op = v[i];
      }
    }
  }

  if (!exista_op_logic) {
    sol = parseaza_expresie_comparativa(v);
    return sol;
  }

  // std::cout << "\noperatorul cel mai putin semnificativ : " << v[poz].val << std::endl;

  for (int i = 0; i < poz; i++)
    l.push_back(v[i]);
  for (int i = poz + 1; i < v.size(); i++)
    r.push_back(v[i]);

  sol->t = op;
  sol->stanga = parseaza_expresie_logica(l);
  sol->dreapta = parseaza_expresie_logica(r);

  if (l.empty())
    sol->stanga = nullptr;
  if (r.empty())
    sol->dreapta = nullptr;

  return sol;
}

bool este_expresie_logica(std::vector<Token> v) {

  int h = 0;
  for (int i = 0; i < v.size(); i++) {
    if (v[i].tip == PARANTEZA)
      continue;

    if (v[i].val == "[") {
      if (!h) // [ trebuie sa fie dupa un nume
        return false;
      int nrd = 0;
      for (; i < v.size(); i++) {
        if (v[i].val == "[")
          nrd++;
        if (v[i].val == "]")
          nrd--;
        if (nrd == 0)
          break;
      }
      if (nrd != 0)
        return false;
      continue;
    }

    if (h) {
      if (v[i].tip != OPERATOR_ARITMETIC && v[i].tip != OPERATOR_COMPARATIV &&
          v[i].tip != OPERATOR_LOGIC)
        return false;
    } else {
      if (v[i].tip != VARIABILA && v[i].tip != NUMAR)
        return false;
    }
    h = !h;
  }

  return true;
}

NodAst *parseaza_linie(std::vector<Token> v, int ind) {

  /*
  citeste", "afiseaza", "daca",
  "cat_timp", "pentru", "executa",
   "continua", "operste
  */

  NodAst *sol = new NodAst(), *solaux;
  std::vector<Token> vaux, vnext;

  if (v.empty())
    return sol;

  if (v[0].tip == VARIABILA && contine(v, "<-")) {

    int p = 0;
    while (v[p].val != "<-")
      p++;

    std::vector<Token> tinta(v.begin(), v.begin() + p);
    vaux.assign(v.begin() + p + 1, v.end());

    sol->t = v[p];
    sol->stanga = parseaza_expresie_aritmetica(tinta);
    sol->dreapta = parseaza_expresie_aritmetica(vaux);

    if (sol->stanga->t.tip != VARIABILA && sol->stanga->t.tip != ELEMENT_VECTOR) {
      std::cerr << "eroare atribuire\n";
      exit(0);
    }
    return sol;
  }

  if (contine(v, "citeste") && v[0].val == "citeste") {

    if (v.size() >= 2) {
      sol->t = v[0];
      vaux.assign(v.begin() + 1, v.end());
      sol->stanga = parseaza_expresie_aritmetica(vaux);
      if (sol->stanga->t.tip != VARIABILA && sol->stanga->t.tip != ELEMENT_VECTOR) {
        std::cerr << "eroare citire\n";
        exit(0);
      }
    } else {
      std::cerr << "eroare citire\n";
      exit(0);
    }

    return sol;
  }

  if (contine(v, "afiseaza") && v[0].val == "afiseaza") {
    if (v.size() >= 2 && v[0].val == "afiseaza" &&
        este_expresie(v, 1, v.size())) {
      sol->t = v[0];

      vaux.clear();
      for (int ii = 1; ii < v.size(); ii++)
        vaux.push_back(v[ii]);
      sol->stanga = parseaza_expresie_aritmetica(vaux);
    } else {
      std::cerr << "eroare afisare\n";
      exit(0);
    }
    return sol;
  }
  // to do : de verificat daca cuvintele-cheie sunt pe pozitiile corecte
  if (contine(v, "daca")) {

    // format : DACA conditie_logica ATUNCI
    //              cod
    //          SFARSIT_DACA
    //          ALTFEL
    //              cod
    //          SFARSIT_ALTFEL

    if (v.size() < 2 || v[v.size() - 1].tip != CUVANT_CHEIE ||
        v[v.size() - 1].val != "atunci") {
      std::cerr << "eroare sintaxa daca\n";
      exit(0);
    }

    vaux = v;

    vaux.erase(vaux.begin() + vaux.size() - 1); // atunci
    vaux.erase(vaux.begin());                   // daca

    if (este_expresie_logica(vaux)) {

      sol->t = v[0]; // daca
      sol->stanga = parseaza_expresie_logica(vaux);

    } else {
      std::cerr << "eroare sintaxa daca\n";
      exit(0);
    }

    return sol;
  }

  if (contine(v, "sfarsit_daca")) {
    if (!(v.size() == 1 && v[0].tip == CUVANT_CHEIE &&
          v[0].val == "sfarsit_daca")) {
      std::cerr << "eroare sfarsit_daca\n";
      exit(0);
    }
    sol->t = v[0];
    return sol;
  }

  if (contine(v, "altfel")) {
    if (!(v.size() == 1 && v[0].val == "altfel")) {
      std::cerr << "aroare sintaxa altfel\n";
      exit(0);
    }
    sol->t = v[0];
    return sol;
  }

  if (contine(v, "sfarsit_altfel")) {

    if (!(v.size() == 1 && v[0].val == "sfarsit_altfel")) {
      std::cerr << "aroare sintaxa sfarsit_altfel\n";
      exit(0);
    }
    sol->t = v[0];
    return sol;
  }

  if (contine(v, "pentru")) {

    // practic un if, doar ca ultima instructiune duce iar la conditia de sus
    /*

    format

      PENTRU instructiune_initiala , expresie logica, instructiune_repetitiva
    ATUNCI cod sfarsit_pentru

    */

    if (!(v.size() >= 4 && v[0].val == "pentru" &&
          v[v.size() - 1].val == "executa")) {
      std::cerr << "eroare for\n";
      exit(0);
    }

    std::vector<Token> inst1, expr, inst2;
    int i;

    for (i = 1; i < v.size(); i++) {
      if (v[i].tip == SEPARATOR && v[i].val == ",")
        break;
      inst1.push_back(v[i]);
    }
    i++;
    for (; i < v.size(); i++) {
      if (v[i].tip == SEPARATOR && v[i].val == ",")
        break;
      expr.push_back(v[i]);
    }
    i++;
    for (; i < v.size(); i++) {
      if (v[i].tip == CUVANT_CHEIE && v[i].val == "executa")
        break;
      inst2.push_back(v[i]);
    }

    sol->t = v[0];
    sol->init = parseaza_linie(inst1, 0);
    sol->stanga = parseaza_expresie_logica(expr);
    sol->dreapta = parseaza_linie(inst2, 0);

    return sol;
  }

  if (contine(v, "sfarsit_pentru")) {
    if (!(v.size() == 1 && v[0].tip == CUVANT_CHEIE &&
          v[0].val == "sfarsit_pentru")) {
      std::cerr << "eroare sfarsit_pentru\n";
      exit(0);
    }
    sol->t = v[0];
    return sol;
  }

  if (contine(v, "cat_timp")) {

    /*
    format

      CAT_TIMP expresie logica EXECUTA
        cod
      sfarsit_cat_timp

    */

    if (!(v.size() >= 2 && v[0].val == "cat_timp" &&
          v[v.size() - 1].val == "executa")) {
      std::cerr << "eroare cat_timp\n";
      exit(0);
    }

    std::vector<Token> expr;
    int i;

    for (i = 1; i < v.size() - 1; i++) {
      if (v[i].tip == SEPARATOR && v[i].val == ",")
        break;
      expr.push_back(v[i]);
    }
    i++;

    sol->t = v[0];
    sol->stanga = parseaza_expresie_logica(expr);

    return sol;
  }

  if (contine(v, "sfarsit_cat_timp")) {
    if (!(v.size() == 1 && v[0].tip == CUVANT_CHEIE &&
          v[0].val == "sfarsit_cat_timp")) {
      std::cerr << "eroare sfarsit_cat_timp\n";
      exit(0);
    }
    sol->t = v[0];
    return sol;
  }

  if (contine(v, "continua")) {
    if (!(v.size() == 1 && v[0].val == "continua")) {
      std::cerr << "eroare continua\n";
      exit(0);
    }
    sol->t = v[0];
    return sol;
  }

  if (contine(v, "opreste")) {
    if (!(v.size() == 1 && v[0].val == "opreste")) {
      std::cerr << "eroare opreste\n";
      exit(0);
    }
    sol->t = v[0];
    return sol;
  }

  std::cerr << "instructiune necunoscuta\n";
  exit(0);
}

void afiseaza_ast(NodAst *node) {

  if (node == nullptr)
    return;

  if (node->stanga == nullptr && node->dreapta == nullptr) {
    std::cout << node->t.val;
    return;
  }

  std::cout << "(";
  afiseaza_ast(node->stanga);
  std::cout << " " << node->t.val << " ";
  afiseaza_ast(node->dreapta);
  std::cout << ")";
}

void testeaza_expresie_logica() {

  std::vector<Token> vec;
  std::string s = "(a + b * (c - 2) < d : 3) & (x != y + z * 4 | m * (n + 1) > p - "
             "q) ^ r + 2 < s * t";
  vec = tokenizeaza(s);
  NodAst *nod;
  nod = parseaza_expresie_logica(vec);

  afiseaza_ast(nod);

  std::cout << std::endl;
}

void afiseaza_linii(LinieCod *nod1) {
  LinieCod *nod = nod1;
  std::cout << std::endl;
  while (nod != nullptr) {
    std::cout << nod->nod->t.val << std::endl;
    nod = nod->next1;
  }
  std::cout << std::endl;
}

LinieCod *radacina = nullptr;

void compileaza_program() {

  std::ifstream fin("pseudocod.txt");
  std::string linie;
  std::vector<Token> vec;
  LinieCod *anterior = nullptr, *curent, *bucla_curenta = nullptr;
  NodAst *aux;

  std::stack<LinieCod *> stiva;

  std::vector<std::pair<LinieCod *, LinieCod *>> paranteze_inchise;

  while (getline(fin, linie)) {

    vec = tokenizeaza(linie);

    if (vec.empty())
      continue; // linie goala

    aux = parseaza_linie(vec, 0);
    curent = new LinieCod(aux);

    if (radacina == nullptr) {
      radacina = curent;
    } else {
      anterior->next1 = curent;
    }

    anterior = curent;
  }

  // afiseaza_linii(radacina);

  curent = radacina;
  while (curent != nullptr) {

    if (curent->nod->t.tip == CUVANT_CHEIE && curent->nod->t.val == "daca") {

      // paranteze CORESPUNZATOARE = poz
      // curent -> next2 duce la else
      // else duce la "final else"

      int nrd = 0;
      LinieCod *poz = curent, *poz2, *poz3;

      while (poz != nullptr) {

        // std::cout << poz->nod->t.val << std::endl;

        if (poz->nod->t.tip == CUVANT_CHEIE && poz->nod->t.val == "daca")
          nrd++;
        if (poz->nod->t.tip == CUVANT_CHEIE &&
            poz->nod->t.val == "sfarsit_daca")
          nrd--;
        if (nrd == 0)
          break;

        poz2 = poz;
        poz = poz->next1;
      }

      if (poz == nullptr) {
        std::cerr << "eroare : daca neinchis\n";
        exit(0);
      }

      // poz corespunde parantezei care inchide if-ul. poate exista un else dupa
      // poz2 e ultima linie din if

      if (poz->next1 != nullptr && poz->next1->nod->t.tip == CUVANT_CHEIE &&
          poz->next1->nod->t.val == "altfel") {
        // exista else
        curent->next2 = poz->next1->next1; // prima linie dupa else

        nrd = 0;
        poz3 = poz->next1;

        while (poz3 != nullptr) {
          if (poz3->nod->t.tip == CUVANT_CHEIE && poz3->nod->t.val == "altfel")
            nrd++;
          if (poz3->nod->t.tip == CUVANT_CHEIE &&
              poz3->nod->t.val == "sfarsit_altfel")
            nrd--;
          if (nrd == 0)
            break;
          poz3 = poz3->next1;
        }

        // poz3 are } pt else

        // poz2->next1 = poz3->next1; // finalul instructiunilor din if sa duca
        // dupa else
        paranteze_inchise.push_back({poz, poz3->next1});
      } else {
        if (poz->next1 == nullptr) {
          // nu mai e nimic dupa
          curent->next2 = nullptr; // asa era si inainte
        } else {
          curent->next2 = poz->next1; // urmatoare linie dupa }
        }
      }
    }

    if (curent->nod->t.tip == CUVANT_CHEIE && curent->nod->t.val == "pentru") {

      // bucla_curenta = curent;
      stiva.push(curent);

      LinieCod *poz = curent;
      int nrd = 0;

      while (poz != nullptr) {

        // std::cout << poz->nod->t.val << std::endl;

        if (poz->nod->t.tip == CUVANT_CHEIE && poz->nod->t.val == "pentru")
          nrd++;
        if (poz->nod->t.tip == CUVANT_CHEIE &&
            poz->nod->t.val == "sfarsit_pentru")
          nrd--;
        if (nrd == 0)
          break;

        poz = poz->next1;
      }

      if (poz == nullptr) {
        std::cerr << "eroare : pentru neinchis\n";
        exit(0);
      }

      // poz points to paranteza inchisa corespunzatoare

      curent->next2 =
          poz->next1; // daca nu intra in for, se duce dupa acolada finala
      // poz -> next1 = curent; // cand termina for-ul, o ia de la inceput
      //  nu merge bagat aici ptr ca poate face infinite loop
      paranteze_inchise.push_back({poz, curent});

      poz->nod->init = curent->nod->dreapta; // ultima instructiune sa aiba a treia
                                         // intructiune din for
    }

    if (curent->nod->t.tip == CUVANT_CHEIE && curent->nod->t.val == "cat_timp") {

      // bucla_curenta = curent;

      stiva.push(curent);

      LinieCod *poz = curent;
      int nrd = 0;

      while (poz != nullptr) {

        // std::cout << poz->nod->t.val << std::endl;

        if (poz->nod->t.tip == CUVANT_CHEIE && poz->nod->t.val == "cat_timp")
          nrd++;
        if (poz->nod->t.tip == CUVANT_CHEIE &&
            poz->nod->t.val == "sfarsit_cat_timp")
          nrd--;
        if (nrd == 0)
          break;

        poz = poz->next1;
      }

      if (poz == nullptr) {
        std::cerr << "eroare : cat_timp neinchis\n";
        exit(0);
      }

      // poz points to paranteza inchisa corespunzatoare

      curent->next2 =
          poz->next1; // daca nu intra in while, se duce dupa acolada finala
      // poz -> next1 = curent; // cand termina while-ul, o ia de la inceput
      //  nu merge bagat aici ptr ca poate face infinite loop
      paranteze_inchise.push_back({poz, curent});
    }

    if (curent->nod->t.tip == CUVANT_CHEIE &&
        curent->nod->t.val == "sfarsit_pentru") {

      if (stiva.empty()) {
        std::cerr << "eroare : pentru neinchis\n";
        exit(0);
      }

      stiva.pop();
    }

    if (curent->nod->t.tip == CUVANT_CHEIE &&
        curent->nod->t.val == "sfarsit_cat_timp") {

      if (stiva.empty()) {
        std::cerr << "eroare : cat_timp neinchis\n";
        exit(0);
      }

      stiva.pop();
    }

    if (curent->nod->t.tip == CUVANT_CHEIE && curent->nod->t.val == "opreste") {

      // opreste cel mai apropiat loop (pentru sau cat_timp) , bucla_curenta

      if (stiva.empty()) {
        std::cerr << "eroare : opreste este in afara unui loop\n";
        exit(0);
      }

      bucla_curenta = stiva.top();

      if (bucla_curenta->nod->t.val == "pentru")
        curent->nod->init = bucla_curenta->nod;

      paranteze_inchise.push_back({curent, bucla_curenta->next2});
    }

    if (curent->nod->t.tip == CUVANT_CHEIE && curent->nod->t.val == "continua") {

      if (stiva.empty()) {
        std::cerr << "eroare : continua este in afara unui loop\n";
        exit(0);
      }

      bucla_curenta = stiva.top();

      // se comporta ca ultima instructiune dintr-un for
      if (bucla_curenta->nod->t.val == "pentru") {
        curent->nod->init = bucla_curenta->nod->dreapta;
      }

      paranteze_inchise.push_back({curent, bucla_curenta});
    }

    curent = curent->next1;
  }

  for (auto &e : paranteze_inchise)
    e.first->next1 = e.second;
}

