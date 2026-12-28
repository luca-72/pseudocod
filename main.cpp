#include <bits/stdc++.h>
#include <cstdlib>
#include <unistd.h>
using namespace std;

enum tipToken {
  VARIABILA,
  NUMAR,
  PARANTEZA,
  CUVANT_CHEIE,
  OPERATOR_LOGIC,
  OPERATOR_COMPARATIV,
  OPERATOR_ARITMETIC,
  ATRIBUIRE, // <-
  SEPARATOR, // ,
  ELEMENT_VECTOR,
  UNKNOWN
};

class token {
public:
  tipToken tip; /// variabila, semn, numar, cuvant cheie
  string val;
  token(tipToken s1, string s2) {
    tip = s1;
    val = s2;
  }
  token() {
    tip = UNKNOWN;
    val = "UNKNOWN";
  }
};

const vector<string> cuvinte_cheie = {
    "citeste",  "afiseaza", "daca",   "cat_timp", "pentru",      "executa",
    "continua", "opreste",  "altfel", "atunci",   "sfarsit_daca",
    "sfarsit_pentru", "sfarsit_cat_timp", "sfarsit_altfel"}; // to do :
                                                                   // completat!

const string operatori_aritmetici = "+*-:%"; // to do
const string operatori_logici = "&|^";
const string operatori_comparativi = "!=<>";
const string seperatori = ",;";

const string operatori_aritmetici_grad1 = "+-";
const string operatori_aritmetici_grad2 = "*:%";

map<string, int> variabile;
map<string, bool> vazut_variabila;

string compute_element_vector(string s){

  string vec, index, var;
  int i=0, x;

  while(i<s.size() && s[i] != '+'){
    vec.push_back(s[i]);
    i++;
  }
  i++;
  while(i<s.size()){
    var.push_back(s[i]); // variabila
    i++;
  }

  x = variabile[var];
  while(x){
    index.push_back(char('0' + (x%10)));
    x /= 10;
  }

  reverse(index.begin(), index.end());

  return vec + "+" + index;

}

vector<token> tokenize(string linie) {

  /*
  atribuire : <-
  citeste
  afiseaza
  daca
  pentru
  cat timp
  executa
  sfarsit
  */

  /// daca a+1< b*(2 +5-(variabila    %6)) atunci

  int i = 0;
  vector<token> sol;
  string variabila, expresie, s;

  while (i < linie.size()) {

    token t;

    while (i < linie.size() && linie[i] == ' ')
      i++; // sterge spatiile de la inceput
    if (i >= linie.size())
      break;

    if (isalpha(linie[i])) {

      s.clear();
      bool hvec = 0;
      while (i < linie.size() && (isalnum(linie[i]) || linie[i] == '_' || linie[i] == '[' || linie[i] == ']')) {
        s.push_back(linie[i]);
        i++;

        if(linie[i] == '[' || linie[i] == ']')
          hvec = 1;
      }

      if(hvec){
        // aaa[bbb] -> aaa+bbb
        string s_vec, s_index;
        int j = 0;
        while(j < s.size() && s[j] != '['){
          s_vec.push_back(s[j]);
          j++;
        }
        j++;
        while(j < s.size() && s[j] != ']'){
          s_index.push_back(s[j]);
          j++;
        }
        if(j != s.size() - 1 || s_vec.empty() || s_index.empty()){
          cout << "eroare declarare element vector\n";
          exit(0);
        }
        t.tip = ELEMENT_VECTOR;
        t.val = s_vec + "+" + s_index;
      }

      else{

        if (find(cuvinte_cheie.begin(), cuvinte_cheie.end(), s) !=
            cuvinte_cheie.end()) {
          // cuvant cheie
          t.tip = CUVANT_CHEIE;
          t.val = s;
        } else {
          // variabila
          t.tip = VARIABILA;
          t.val = s;
        }
      }
      
      sol.push_back(t);
      continue;
    }

    if (isdigit(linie[i])) {

      s.clear();
      while (i < linie.size() && isdigit(linie[i])) {
        s.push_back(linie[i]);
        i++;
      }

      t.tip = NUMAR;
      t.val = s;
      sol.push_back(t);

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

    if (seperatori.find(linie[i]) != std::string::npos) {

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

//********** parser **********//

class ASTnode {

public:
  token t;
  ASTnode *left;
  ASTnode *right;
  ASTnode *init;
  bool hinit; // pentru for-uri, daca intructiunea de initializare a avut loc (poor design, i know)

  ASTnode(token tok) {
    t = tok;
    left = nullptr;
    right = nullptr;
    init = nullptr;
    hinit = false;
  }
  ASTnode() {
    t = token();
    left = nullptr;
    right = nullptr;
    init = nullptr;
    hinit = false;
  }
};

bool contine(vector<token> v, string s) {

  for (token e : v)
    if (e.val == s)
      return true;
  return false;
}

bool este_expresie(vector<token> v, int l, int r) {

  // trebuie sa contina numai variabile, numere, operatori aritmetici sau
  // paranteze

  if (l == r)
    return false; // empty

  for (int i = l; i < r; i++) {
    token e = v[i];
    if (!(e.tip == VARIABILA || e.tip == NUMAR || e.tip == ELEMENT_VECTOR || e.tip == OPERATOR_LOGIC ||
          e.tip == OPERATOR_COMPARATIV || e.tip == OPERATOR_ARITMETIC || e.tip == PARANTEZA))
      return false;
  }
  return true;
}

bool are_operator_aritmetic(vector<token> v) {

  for (token e : v)
    if (e.tip == OPERATOR_ARITMETIC)
      return true;
  return false;
}

stack<int> stiva;
bool parantezat(vector<token> v, bool &corect) {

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

void elimina_paranteze(vector<token> &v) {

  if(v.empty())
    return;

  while (!stiva.empty())
    stiva.pop();

  for (int i = 0; i < v.size() - 1; i++) {

    token e = v[i];

    if (e.tip == PARANTEZA) {
      if (e.val == "(") {
        stiva.push(i);
      } else {
        if (stiva.empty()) {
          cout << "eroare : expresie parantezata gresit";
          exit(0);
        }
        stiva.pop();
      }
    }
  }

  if (v[v.size() - 1].val == ")") {
    if (stiva.empty()) {
      cout << "eroare : expresie parantezata gresit";
      exit(0);
    }
    if (!stiva.empty() && stiva.top() == 0) {
      // are paranteze inutile la inceput si final
      v.erase(v.begin() + v.size() - 1);
      v.erase(v.begin());
    }
  }
}

ASTnode *parse_expresie_aritmetica(vector<token> v) {

  // for(token e : v) cout << e.val << " "; cout << endl;

  ASTnode *sol;
  vector<token> vaux;

  bool corect_parantezat = 1;
  bool exista_op = 0;

  elimina_paranteze(v);

  /*
  if(!are_operator_aritmetic(v)){
      // un singur element

      if(v.size() > 1){
          cout << "eroare parsare expresie aritmetica\n";
          exit(0);
      }

      sol = new ASTnode(v[0]);
      return sol;

  }
      */

  // luam operatorul cel mai putin semnificant si impartim in functie de el (la
  // stanga si dreapa)

  int i, poz, grad, mini;

  grad = 0; // gradul de indentare in paranteze
  mini = INT_MAX;

  for (i = v.size() - 1; i >= 0; i--) {

    if (v[i].tip == OPERATOR_ARITMETIC) {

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

    if (v[i].tip == PARANTEZA) {

      if (v[i].val == "(")
        grad++;
      else
        grad--;
    }
  }

  if (grad != 0) {
    cout << "eroare paranteze\n";
    exit(0);
  }

  if (exista_op == false) {
    if (v.size() == 1 && (v[0].tip == VARIABILA || v[0].tip == NUMAR || v[0].tip == ELEMENT_VECTOR)) {
      sol = new ASTnode(v[0]);
      return sol;
    } else {
      cout << "eroare : expresie aritmetica incorecta\n";
      exit(0);
    }
  }

  /// impartim in funtie de poz
  sol = new ASTnode();
  sol->t = v[poz]; // operatorul

  vaux.clear();
  for (i = 0; i < poz; i++)
    vaux.push_back(v[i]);
  sol->left = parse_expresie_aritmetica(vaux);

  vaux.clear();
  for (i = poz + 1; i < v.size(); i++)
    vaux.push_back(v[i]);
  sol->right = parse_expresie_aritmetica(vaux);

  return sol;
}

ASTnode *parse_expresie_comparativa(vector<token> v) {

  /*
  cout << "\nse rezolva expresia comparativa\n";
  for (auto e : v)
    cout << e.val << " ";
  cout << endl;
  */

  // (a + 2) * (1-b) <= c+2*(1-0)

  // un sigur operator comparativ!

  ASTnode *sol = new ASTnode;
  token op_comp;
  vector<token> l, r;

  if (v.empty()) {
    cout << "eroare evaluare expresie comparativa : expresie goala\n";
    exit(0);
  }

  elimina_paranteze(v);

  if (v.empty()) {
    cout << "eroare evaluare expresie comparativa : expresie goala\n";
    exit(0);
  }

  if (v[v.size() - 1].val == ")") {
    if (stiva.empty()) {
      cout << "eroare : expresie parantezata gresit";
      exit(0);
    }
    if (!stiva.empty() && stiva.top() == 0) {
      // are paranteze inutile la inceput si final
      v.erase(v.begin() + v.size() - 1);
      v.erase(v.begin());
    }
  }

  bool h = 0;

  for (token e : v) {

    if (e.tip == OPERATOR_COMPARATIV) {
      if (h) {
        cout << "eroare : mai multi operatori comparativi intr-o expresie\n";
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
  sol->left = parse_expresie_aritmetica(l);
  sol->right = parse_expresie_aritmetica(r);

  if (l.empty())
    sol->left = nullptr;
  if (r.empty())
    sol->right = nullptr;

  return sol;
}

ASTnode *parse_expresie_logica(vector<token> v) {

  /*
  cout << "\nse rezolva expresia logica\n";
  for (auto e : v)
    cout << e.val << " ";
  cout << endl;

  */

  if (v.empty()) {
    cout << "eroare : expresie logica goala (nu stiu exact cum)\n";
    exit(0);
  }

  /*
      analog cu parse_expresie_aritmetica
      luam cel mai putin semnificativ operator logic

      practic sunt mai multe expresii comparative legate prin operatori logici
  */

  int grad = 0; // grad parantezare

  stack<int> stiva;

  ASTnode *sol = new ASTnode;

  elimina_paranteze(v);

  if (v.empty()) {
    cout << "eroare evaluare expresie logica : expresie goala\n";
    exit(0);
  }

  // luam operatorul cel mai putin semnificativ in ordinea (&, ^, |)

  grad = 0;
  int poz = v.size() - 1; // daca nu e niciun operator logic
  int ord, ordmax = -1;
  token op;
  vector<token> l, r;
  bool exista_op_logic = 0;

  for (int i = v.size() - 1; i >= 0; i--) {

    token e = v[i];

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
    sol = parse_expresie_comparativa(v);
    return sol;
  }

  //cout << "\noperatorul cel mai putin semnificativ : " << v[poz].val << endl;

  for (int i = 0; i < poz; i++)
    l.push_back(v[i]);
  for (int i = poz + 1; i < v.size(); i++)
    r.push_back(v[i]);

  sol->t = op;
  sol->left = parse_expresie_logica(l);
  sol->right = parse_expresie_logica(r);

  if (l.empty())
    sol->left = nullptr;
  if (r.empty())
    sol->right = nullptr;

  return sol;
}

bool este_expresie_logica(vector<token> v) {

  int h = 0;
  for(int i = 0;i<v.size();i++){
    if(v[i].tip == PARANTEZA)
      continue;
    if(h){
      if(v[i].tip != OPERATOR_ARITMETIC && v[i].tip != OPERATOR_COMPARATIV && v[i].tip != OPERATOR_LOGIC)
        return false;
    }
    else{
      if(v[i].tip != VARIABILA && v[i].tip != NUMAR && v[i].tip != ELEMENT_VECTOR)
        return false;
    }
    h = !h;
  }

  return true;

}

ASTnode *parse_line(vector<token> v, int ind) {

  /*
  citeste", "afiseaza", "daca",
  "cat_timp", "pentru", "executa",
   "continua", "operste
  */

  ASTnode *sol = new ASTnode(), *solaux;
  vector<token> vaux, vnext;

  if (v.empty())
    return sol;

  if (v.size() >= 3 && (v[0].tip == VARIABILA || v[0].tip == ELEMENT_VECTOR) && v[1].tip == ATRIBUIRE) {

    // VARIABILA <- EXPRESIE

    sol->t = v[1];
    sol->left = new ASTnode(v[0]);

    vaux.assign(v.begin() + 2, v.end());
    sol->right = parse_expresie_aritmetica(vaux);

    return sol;
  }

  if (contine(v, "citeste") && v[0].val == "citeste") {
    if (v.size() >= 2 && v[0].val == "citeste" && (v[1].tip == VARIABILA || v[1].tip == ELEMENT_VECTOR)) {
      sol->t = v[0];
      sol->left = new ASTnode(v[1]);
    } else {
      cout << "eroare citire\n";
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
      sol->left = parse_expresie_aritmetica(vaux);
    } else {
      cout << "eroare afisare\n";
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
      cout << "eroare sintaxa daca\n";
      exit(0);
    }

    vaux = v;

    vaux.erase(vaux.begin() + vaux.size() - 1); // atunci
    vaux.erase(vaux.begin());                   // daca

    if (este_expresie_logica(vaux)) {

      sol->t = v[0]; // daca
      sol->left = parse_expresie_logica(vaux);

    } else {
      cout << "eroare sintaxa daca\n";
      exit(0);
    }

    return sol;
  }

  if (contine(v, "sfarsit_daca")) {
    if(!(v.size() == 1 && v[0].tip == CUVANT_CHEIE && v[0].val == "sfarsit_daca")){
      cout << "eroare sfarsit_daca\n";
      exit(0);
    }
    sol->t = v[0];
    return sol;
  }

  if(contine(v, "altfel")){
    if(!(v.size() == 1 && v[0].val == "altfel")){
      cout << "aroare sintaxa altfel\n";
      exit(0);
    }
    sol -> t = v[0];
    return sol;
  }

  if(contine(v, "sfarsit_altfel")){

    if(!(v.size() == 1 && v[0].val == "sfarsit_altfel")){
      cout << "aroare sintaxa sfarsit_altfel\n";
      exit(0);
    }
    sol -> t = v[0];
    return sol;
  }

  if (contine(v, "pentru")) {

    // practic un if, doar ca ultima instructiune duce iar la conditia de sus
    /*
    
    format

      PENTRU instructiune_initiala , expresie logica, instructiune_repetitiva ATUNCI
        cod
      sfarsit_pentru
    
    */

    if(!(v.size() >= 4 && v[0].val == "pentru" && v[v.size()-1].val == "executa")){
      cout << "eroare for\n";
      exit(0);
    }

    vector<token> inst1, expr, inst2;
    int i;

    for(i = 1; i < v.size();i++){
      if(v[i].tip == SEPARATOR && v[i].val == ",")
        break;
      inst1.push_back(v[i]);
    }
    i++;
    for(; i < v.size();i++){
      if(v[i].tip == SEPARATOR && v[i].val == ",")
        break;
      expr.push_back(v[i]);
    }
    i++;
    for(; i < v.size();i++){
      if(v[i].tip == CUVANT_CHEIE && v[i].val == "executa")
        break;
      inst2.push_back(v[i]);
    }

    sol -> t = v[0];
    sol -> init = parse_line(inst1, 0); 
    sol ->left = parse_expresie_logica(expr);
    sol -> right = parse_line(inst2, 0);

    return sol;
  }

  if (contine(v, "sfarsit_pentru")) {
    if(!(v.size() == 1 && v[0].tip == CUVANT_CHEIE && v[0].val == "sfarsit_pentru")){
      cout << "eroare sfarsit_pentru\n";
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

    if(!(v.size() >= 2 && v[0].val == "cat_timp" && v[v.size()-1].val == "executa")){
      cout << "eroare cat_timp\n";
      exit(0);
    }

    vector<token> expr;
    int i;

    for(i = 1; i < v.size() - 1;i++){
      if(v[i].tip == SEPARATOR && v[i].val == ",")
        break;
      expr.push_back(v[i]);
    }
    i++;

    sol -> t = v[0];
    sol ->left = parse_expresie_logica(expr);

    return sol;
  }

  if (contine(v, "sfarsit_cat_timp")) {
    if(!(v.size() == 1 && v[0].tip == CUVANT_CHEIE && v[0].val == "sfarsit_cat_timp")){
      cout << "eroare sfarsit_cat_timp\n";
      exit(0);
    }
    sol->t = v[0];
    return sol;
  }

  if (contine(v, "continua")) {
    if(!(v.size() == 1 && v[0].val == "continua")){
      cout << "eroare continua\n";
      exit(0);
    }
    sol->t = v[0];
    return sol;
  }
  
  if (contine(v, "opreste")) {
    if(!(v.size() == 1 && v[0].val == "opreste")){
      cout << "eroare opreste\n";
      exit(0);
    }
    sol->t = v[0];
    return sol;
  }

  return sol;
}

class linieCod{

  public : 

    ASTnode *nod; // linia de cod propriu-zisa
    linieCod *next1; // urmatoarea linie de cod in mod normal
    linieCod *next2; // urmatoare linie de cod in caz de esec (else, final de for, etc.)

    linieCod(){
      nod = nullptr;
      next1 = nullptr;
      next2 = nullptr;
    }
    linieCod(ASTnode *x){
      nod = x;
      next1 = nullptr;
      next2 = nullptr;
    }

};

int compute_ASTnode(ASTnode *nod){

  if(nod == nullptr)
    return 0;

  token curr = nod->t;

  if(curr.tip == NUMAR)
    return stoi(nod->t.val);

  if(curr.tip == VARIABILA)
    return variabile[nod->t.val];

  if(curr.tip == ELEMENT_VECTOR)
    return variabile[compute_element_vector(nod->t.val)];
  

  if(curr.tip == OPERATOR_LOGIC){

    if(curr.val == "&")
      return bool(compute_ASTnode(nod->left) & compute_ASTnode(nod->right));
    if(curr.val == "|")
      return bool(compute_ASTnode(nod->left) | compute_ASTnode(nod->right));
    if(curr.val == "^")
      return bool(compute_ASTnode(nod->left) ^ compute_ASTnode(nod->right));

  }

  if(curr.tip == OPERATOR_COMPARATIV){

    if(curr.val == ">")
      return bool(compute_ASTnode(nod->left) > compute_ASTnode(nod->right));
    if(curr.val == "<")
      return bool(compute_ASTnode(nod->left) < compute_ASTnode(nod->right));
    if(curr.val == "=")
      return bool(compute_ASTnode(nod->left) == compute_ASTnode(nod->right));
    if(curr.val == ">=")
      return bool(compute_ASTnode(nod->left) >= compute_ASTnode(nod->right));
    if(curr.val == "<=")
      return bool(compute_ASTnode(nod->left) <= compute_ASTnode(nod->right));
    if(curr.val == "!=")
      return bool(compute_ASTnode(nod->left) != compute_ASTnode(nod->right));
  }

  if(curr.tip == OPERATOR_ARITMETIC){

    if(curr.val == "+")
      return compute_ASTnode(nod->left) + compute_ASTnode(nod->right);
    if(curr.val == "-")
      return compute_ASTnode(nod->left) - compute_ASTnode(nod->right);
    if(curr.val == "*")
      return compute_ASTnode(nod->left) * compute_ASTnode(nod->right);
    if(curr.val == ":"){
      if(compute_ASTnode(nod->right) == 0){
        cout << "eroare : impartire prin 0\n";
        exit(0);
      }
      return compute_ASTnode(nod->left) / compute_ASTnode(nod->right);
    }
    if(curr.val == "%"){
      if(compute_ASTnode(nod->right) == 0){
        cout << "eroare : impartire prin 0\n";
        exit(0);
      }
      return compute_ASTnode(nod->left) % compute_ASTnode(nod->right);
    }

  }

  return 0;

}

int run_line(ASTnode *nod) { 
    
    if (nod->t.tip == CUVANT_CHEIE){

        if(nod->t.val == "citeste"){
            string var;
            if(nod->left->t.tip == VARIABILA)
              var = nod->left->t.val;
            else
              var = compute_element_vector(nod->left->t.val);
              
            int val;
            cin >> val;
            variabile[var] = val;
            return 0;
        }

        if(nod->t.val == "afiseaza"){
          int val = compute_ASTnode(nod->left);
          cout << val << "\n";
          return 0;
        }

        if(nod->t.val == "daca"){
          int val = compute_ASTnode(nod->left);
          if(val)
            return 0;
          else
            return 1;
        }

        if(nod->t.val == "pentru"){

          if(nod->hinit == 0){
              run_line(nod->init);
              nod->hinit = 1;
          }
          
          int val = compute_ASTnode(nod->left);
          if(val){
            //run_line(nod->right);
            return 0;
          }
          else {
            nod->hinit = 0; 
            return 1;
          }
      
        }

        if(nod->t.val == "sfarsit_pentru"){
          run_line(nod->init); // a treia instructiune din for, aia care se repeta
          return 0;
        }

        if(nod->t.val == "cat_timp"){
          int val = compute_ASTnode(nod->left);
          if(val)
            return 0;
          else
            return 1;
        }

        if(nod->t.val == "opreste")
          return 0;

        if(nod->t.val == "continua"){
          if(nod->init != nullptr)
            run_line(nod->init);
          return 0;
        }
      }

    if(nod->t.tip == ATRIBUIRE){

      // variabila <- expresie aritmetica

      string var = nod->left->t.val;
      int val = compute_ASTnode(nod->right);
      variabile[var] = val;
      return 0;

    }

  return 0;

}

void afis() {

  cout << endl;
  for(auto e : variabile)
    cout << e.first << " "  << e.second << endl;
  cout << endl;

}

void print_ast(ASTnode *node) {

  if (node == nullptr)
    return;

  if (node->left == nullptr && node->right == nullptr) {
    cout << node->t.val;
    return;
  }

  cout << "(";
  print_ast(node->left);
  cout << " " << node->t.val << " ";
  print_ast(node->right);
  cout << ")";
}

void test() {

  vector<token> vec;
  string s = "(a + b * (c - 2) < d : 3) & (x != y + z * 4 | m * (n + 1) > p - "
             "q) ^ r + 2 < s * t";
  vec = tokenize(s);
  ASTnode *nod;
  nod = parse_expresie_logica(vec);

  print_ast(nod);

  cout << endl;
}

void afis_vec(vector<token> vec){

  cout << endl;
  for(token e : vec)
    cout << e.tip << " " << e.val << endl;
  cout << endl;

}

void afis_lines(linieCod *nod1){
  linieCod *nod = nod1;
  cout << endl;
  while(nod!=nullptr){
    cout << nod->nod->t.val << endl;
    nod = nod -> next1;
  }
  cout << endl;
}

linieCod *root = nullptr;

void compile(){

  ifstream fin("pseudocod.txt");
  string linie;
  vector<token> vec;
  linieCod *prev = nullptr, *curr, *last_loop = nullptr;
  ASTnode *aux;

  stack<linieCod*> stiva;

  vector<pair<linieCod*, linieCod*>> paranteze_inchise;

  while(getline(fin, linie)){

    vec = tokenize(linie);
    aux = parse_line(vec, 0);
    curr = new linieCod(aux);

    if(root == nullptr){
      root = curr;
    }
    else{
      prev->next1 = curr;
    }

    prev = curr;

  }

  //afis_lines(root);

  curr = root;
  while(curr != nullptr){

    if(curr->nod->t.tip == CUVANT_CHEIE && curr->nod->t.val == "daca"){

      // paranteze CORESPUNZATOARE = poz
      // curr -> next2 duce la else
      // else duce la "final else"
      
      int nrd = 0;
      linieCod *poz = curr, *poz2, *poz3;

      while(poz != nullptr){

        //cout << poz->nod->t.val << endl; 

        if(poz->nod->t.tip == CUVANT_CHEIE && poz->nod->t.val == "daca")
          nrd++;
        if(poz->nod->t.tip == CUVANT_CHEIE && poz->nod->t.val == "sfarsit_daca")
          nrd--;
        if(nrd == 0)
          break;

        poz2 = poz;
        poz = poz->next1;
      }

      if(poz == nullptr){
        cout << nrd << "   ";
        cout << "eroare : daca neinchis1\n";
        exit(0);
      }

      // poz corespunde parantezei care inchide if-ul. poate exista un else dupa
      // poz2 e ultima linie din if

      if(poz->next1 != nullptr && poz->next1->nod->t.tip == CUVANT_CHEIE && poz->next1->nod->t.val == "altfel"){
        // exista else
        curr ->next2 = poz->next1->next1; // prima linie dupa else

        nrd = 0;
        poz3 = poz->next1;

        while(poz3 != nullptr){
          if(poz3->nod->t.tip == CUVANT_CHEIE && poz3->nod->t.val == "altfel")
            nrd++;
          if(poz3->nod->t.tip == CUVANT_CHEIE && poz3->nod->t.val == "sfarsit_altfel")
            nrd--;
          if(nrd == 0)
            break;
          poz3 = poz3->next1;
        }

        // poz3 are } pt else

        //poz2->next1 = poz3->next1; // finalul instructiunilor din if sa duca dupa else
        paranteze_inchise.push_back({poz2, poz3->next1});
      } 
      else{
        if(poz->next1 == nullptr){
          // nu mai e nimic dupa
          curr -> next2 = nullptr; // asa era si inainte
        }
        else {
          curr -> next2 = poz->next1; // urmatoare linie dupa }
        }
      }

    }

    if(curr->nod->t.tip == CUVANT_CHEIE && curr->nod->t.val == "pentru"){

      //last_loop = curr;
      stiva.push(curr);

      linieCod *poz = curr;
      int nrd = 0;

      while(poz != nullptr){

        //cout << poz->nod->t.val << endl; 

        if(poz->nod->t.tip == CUVANT_CHEIE && poz->nod->t.val == "pentru")
          nrd++;
        if(poz->nod->t.tip == CUVANT_CHEIE && poz->nod->t.val == "sfarsit_pentru")
          nrd--;
        if(nrd == 0)
          break;

        poz = poz->next1;
      }

      if(poz == nullptr){
        cout << "eroare : pentru neinchis\n";
        exit(0);
      }

      // poz points to paranteza inchisa corespunzatoare

      curr -> next2 = poz -> next1; // daca nu intra in for, se duce dupa acolada finala
      //poz -> next1 = curr; // cand termina for-ul, o ia de la inceput
                             // nu merge bagat aici ptr ca poate face infinite loop
      paranteze_inchise.push_back({poz, curr});

      poz->nod->init = curr->nod->right; // ultima instructiune sa aiba a treia intructiune din for

    }

    if(curr->nod->t.tip == CUVANT_CHEIE && curr->nod->t.val == "cat_timp"){

      //last_loop = curr;

      stiva.push(curr);

      linieCod *poz = curr;
      int nrd = 0;

      while(poz != nullptr){

        //cout << poz->nod->t.val << endl; 

        if(poz->nod->t.tip == CUVANT_CHEIE && poz->nod->t.val == "cat_timp")
          nrd++;
        if(poz->nod->t.tip == CUVANT_CHEIE && poz->nod->t.val == "sfarsit_cat_timp")
          nrd--;
        if(nrd == 0)
          break;

        poz = poz->next1;
      }

      if(poz == nullptr){
        cout << "eroare : cat_timp neinchis\n";
        exit(0);
      }

      // poz points to paranteza inchisa corespunzatoare

      curr -> next2 = poz -> next1; // daca nu intra in while, se duce dupa acolada finala
      //poz -> next1 = curr; // cand termina while-ul, o ia de la inceput
                             // nu merge bagat aici ptr ca poate face infinite loop
      paranteze_inchise.push_back({poz, curr});

    }

    if(curr->nod->t.tip == CUVANT_CHEIE && curr->nod->t.val == "sfarsit_pentru"){

      if(stiva.empty()){
        cout << "eroare : pentru neinchis\n";
        exit(0);
      }

      stiva.pop();

    }

    if(curr->nod->t.tip == CUVANT_CHEIE && curr->nod->t.val == "sfarsit_cat_timp"){

      if(stiva.empty()){
        cout << "eroare : cat_timp neinchis\n";
        exit(0);
      }

      stiva.pop();

    }
    
    if(curr->nod->t.tip == CUVANT_CHEIE && curr->nod->t.val == "opreste"){

      //opreste cel mai apropiat loop (pentru sau cat_timp) , last_loop

      //curr -> next1 = last_loop -> next2;

      if(stiva.empty()){
        cout << "eroare : opreste este in afara unui loop\n";
        exit(0);
      }

      last_loop = stiva.top();

      paranteze_inchise.push_back({curr, last_loop->next2});

    }

    if(curr->nod->t.tip == CUVANT_CHEIE && curr->nod->t.val == "continua"){

      if(stiva.empty()){
        cout << "eroare : continua este in afara unui loop\n";
        exit(0);
      }

      last_loop = stiva.top();

// se comporta ca ultima instructiune dintr-un for

      paranteze_inchise.push_back({curr, last_loop});

    }

    curr = curr -> next1;

  }

  

  for(auto &e : paranteze_inchise)
    e.first->next1 = e.second;

}

void run(){

  linieCod *curr = root;

  int step;

  while(curr != nullptr){

    step = run_line(curr->nod);

    //cout << curr->nod->t.val << " " << step << endl;

    if(step == 0)
      curr = curr->next1;
    else
      curr = curr ->next2;
  }

}

int32_t main() {

  /*
  vector<token> vec = tokenize("a <- 3 + (4- 2)");

  //afis_vec(vec);

  ASTnode *nod = parse_line(vec, 0);

  //print_ast(nod);

  run_line(nod);

  afis();
  */

  compile();
  run();
}
