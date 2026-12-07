#include<bits/stdc++.h>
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
    UNKNOWN#include<bits/stdc++.h>
#include <cstdlib>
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
    UNKNOWN
};

class token{
    public :

    tipToken tip; /// variabila, semn, numar, cuvant cheie
    string val;
    token(tipToken s1, string s2){
        tip = s1;
        val = s2;
    }
    token(){
        tip = UNKNOWN;
        val = "UNKNOWN";
    }
};

const vector<string> cuvinte_cheie = {"citeste", "afiseaza", "daca",
                                     "cat_timp", "pentru", "executa",
                                     "continua", "operste", "altfel",
                                     "atunci", "sfarsit_daca"}; // to do : completat!

const string operatori_aritmetici = "+*-:"; // to do
const string operatori_logici = "&|^"; 
const string operatori_comparativi = "!=<>";
const string seperatori = ",;";

const string operatori_aritmetici_grad1 = "+-";
const string operatori_aritmetici_grad2 = "*:";

map<string, int> variabile;
map<string, bool> vazut_variabila;

vector<token> tokenize(string linie){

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

    int i=0;
    vector<token> sol;
    string variabila, expresie, s;

    while(i < linie.size()){

        token t;

        while(i<linie.size() && linie[i] == ' ')
            i++; // sterge spatiile de la inceput
        if(i >= linie.size())
            break;

        if(isalpha(linie[i])){

            s.clear();
            while(i<linie.size() && isalnum(linie[i])){
                s.push_back(linie[i]);
                i++;
            }

            if(find(cuvinte_cheie.begin(), cuvinte_cheie.end(), s) != cuvinte_cheie.end()){
                // cuvant cheie
                t.tip = CUVANT_CHEIE;
            }
            else{
                // variabila
                t.tip = VARIABILA;
            }
            t.val = s;

            sol.push_back(t);
            continue;

        }

        if(isdigit(linie[i])){

            s.clear();
            while(i<linie.size() && isdigit(linie[i])){
                s.push_back(linie[i]);
                i++;
            }

            t.tip = NUMAR;
            t.val = s;
            sol.push_back(t);

            continue;

        }

        if(i+1<linie.size() && linie[i] == '<' && linie[i+1] == '-'){

            t.tip = ATRIBUIRE;
            t.val = "<-"; // nu ar trebui sa fie nevoie
            sol.push_back(t);
            
            i += 2;
            continue;

        }

        if(linie[i] == '(' || linie[i] == ')'){

            t.tip = PARANTEZA;
            t.val.clear(); t.val.push_back(linie[i]);
            sol.push_back(t);

            i++;
            
            continue;
        }

        if(operatori_aritmetici.find(linie[i]) != std::string::npos){

            t.tip = OPERATOR_ARITMETIC;
            t.val.clear(); t.val.push_back(linie[i]);
            sol.push_back(t);

            i++;
            
            continue;

        }

        if(operatori_logici.find(linie[i]) != std::string::npos){

            t.tip = OPERATOR_LOGIC;
            t.val.clear(); t.val.push_back(linie[i]);
            sol.push_back(t);

            i++;
            
            continue;

        }

        if(operatori_comparativi.find(linie[i]) != std::string::npos){

            // !! poate fi <= , doua caractere

            s.clear();
            s.push_back(linie[i]);

            if(i+1<linie.size() && operatori_comparativi.find(linie[i+1]) != std::string::npos){
                s.push_back(linie[i+1]);
                i++;
            }

            t.tip = OPERATOR_COMPARATIV;
            t.val = s;
            sol.push_back(t);

            i++;
            
            continue;

        }       

        if(seperatori.find(linie[i]) != std::string::npos){

            t.tip = SEPARATOR;
            t.val.clear(); t.val.push_back(linie[i]);
            sol.push_back(t);

            i++;
            
            continue;

        }

        if(i+1 < linie.size() && linie[i] == '/' && linie[i+1] == '/'){
            // restu e comentat
            break;
        }
        
        t.tip = UNKNOWN;
        t.val.clear(); t.val.push_back(linie[i]);
        i++;
       
    }

    return sol;

}

//********** parser **********//

class ASTnode{

    public :
        token t;
        ASTnode *left;
        ASTnode *right;
        ASTnode *next;

    ASTnode(token tok){
        t = tok;
        left = nullptr;
        right = nullptr;
        next = nullptr;
    }
    ASTnode(){
        left = nullptr;
        right = nullptr;
        next = nullptr;
    }
};

bool contine(vector<token> v, string s){

    for(token e : v)
        if(e.val == s)
            return true;
    return false;

}

bool este_expresie(vector<token> v, int l, int r){

    // trebuie sa contina numai variabile, numere, operatori aritmetici sau paranteze

    if(l == r)
        return false; // empty

    for(int i = l;i < r;i++){
        token e = v[i];
        if(!(e.tip == VARIABILA || e.tip == NUMAR || e.tip == OPERATOR_ARITMETIC || e.tip == PARANTEZA))
            return false;
    
    }
    return true;

}

bool are_operator_aritmetic(vector<token> v){

    for(token e : v)
        if(e.tip == OPERATOR_ARITMETIC)
            return true;
    return false;

}

stack<int> stiva;
bool parantezat(vector<token> v, bool &corect){

    // nu cred ca mai e folosita

    while(!stiva.empty())
        stiva.pop();

    corect = true;

    if(!(v.size() >= 2 && v[0].tip == PARANTEZA && v[0].val == "(" && v[v.size()-1].tip == PARANTEZA && v[v.size()-1].val == ")")){
        return false;
    }

    // verifica daca este ceva de genul (a+4-2*(2+1))
    for(int i=0;i<v.size()-1;i++){

        if(v[i].tip == PARANTEZA){

            if(v[i].val == "(")
                stiva.push(i);
            else{
                if(stiva.empty()){
                    // nu e corect parantezat
                    corect = false;
                    return true;
                }
                stiva.pop();
            }

        }

    }

    if(stiva.empty()){
        corect = false;
        return true;
    }

    int varf = stiva.top();
    stiva.pop();

    if(stiva.empty() && varf == 0)
        return true;
    if(!stiva.empty()){
        corect = false;
        return true;
    }
    return false;

}

void elimina_paranteze(vector<token> &v){

    while(!stiva.empty())
        stiva.pop();

    for(int i=0;i<v.size()-1;i++){

        token e = v[i];

        if(e.tip == PARANTEZA){
            if(e.val == "("){
                stiva.push(i);
            }
            else{
                if(stiva.empty()){
                    cout << "eroare : expresie parantezata gresit";
                    exit(0);
                }
                stiva.pop();
            }
        }

    }

    if(v[v.size()-1].val == ")"){
        if(stiva.empty()){
            cout << "eroare : expresie parantezata gresit";
            exit(0);
        }
        if(!stiva.empty() && stiva.top() == 0){
            // are paranteze inutile la inceput si final
            v.erase(v.begin() + v.size()-1);
            v.erase(v.begin());
        }
    }
}


ASTnode* parse_expresie_aritmetica(vector<token> v){

    for(token e : v) cout << e.val << " "; cout << endl;


    ASTnode* sol;
    vector<token> vaux;

    bool corect_parantezat;

    elimina_paranteze(v);

    if(!are_operator_aritmetic(v)){
        // un singur element

        if(v.size() > 1){
            cout << "eroare parsare expresie aritmetica\n";
            exit(0);
        }

        sol = new ASTnode(v[0]);
        return sol;

    }

    // luam operatorul cel mai putin semnificant si impartim in functie de el (la stanga si dreapa)

    int i, poz, grad, mini;

  

        grad = 0; // gradul de indentare in paranteze
        mini = INT_MAX;

        for(i=0;i<v.size();i++){

            if(v[i].tip == OPERATOR_ARITMETIC){

                if(operatori_aritmetici_grad1.find(v[i].val) != std::string::npos){
                    // + sau -, grad
                    if(grad == 0){
                        // trb verificat grad==0 pt cazul (a+b)*c
                        if(mini > grad){
                            mini = grad;
                            poz = i;
                        }
                    }
                }
                else{
                    // * sau :, grad+1
                    if(grad == 0){
                        if(mini > grad + 1){
                            mini = grad + 1;
                            poz = i;
                        }
                    }
                }

            }

            if(v[i].tip == PARANTEZA){

                if(v[i].val == "(")
                    grad++;
                else
                    grad--;

            }

        }

        if(grad != 0){
            cout << "eroare paranteze\n";
            exit(0);
        }

        /// impartim in funtie de poz
        sol = new ASTnode();
        sol -> t = v[poz]; // operatorul

        vaux.clear();
        for(i=0;i<poz;i++)
            vaux.push_back(v[i]);
        sol -> left = parse_expresie_aritmetica(vaux);

        vaux.clear();
        for(i=poz+1;i<v.size();i++)
            vaux.push_back(v[i]);
        sol -> right = parse_expresie_aritmetica(vaux);

    return sol;

}


ASTnode* parse_expresie_comparativa(vector<token> v){

    // (a + 2) * (1-b) <= c+2*(1-0)

    // un sigur operator comparativ!

    ASTnode *sol = new ASTnode;
    token op_comp;
    vector<token> l, r;

    elimina_paranteze(v);

    if(v[v.size()-1].val == ")"){
        if(stiva.empty()){
            cout << "eroare : expresie parantezata gresit";
            exit(0);
        }
        if(!stiva.empty() && stiva.top() == 0){
            // are paranteze inutile la inceput si final
            v.erase(v.begin() + v.size()-1);
            v.erase(v.begin());
        }
    }

    bool h=0;

    for(token e : v){

        if(e.tip == OPERATOR_COMPARATIV){
            if(h){
                cout << "eroare : mai multi operatori comparativi intr-o expresie\n";
                exit(0);
            }
            h = 1;
            op_comp = e;
            continue;
        }

        if(!h)
            l.push_back(e);
        else
            r.push_back(e);

    }

    sol -> t = op_comp;
    sol -> left = parse_expresie_aritmetica(l);
    sol -> right = parse_expresie_aritmetica(r);

    if(l.empty())
        sol -> left = nullptr;
    if(r.empty())
        sol -> right = nullptr;

    return sol;

}

ASTnode* parse_expresie_logica(vector<token> v){

    if(v.empty()){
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

    ASTnode* sol = new ASTnode;

    elimina_paranteze(v);

    // luam operatorul cel mai putin semnificativ in ordinea (&, ^, |)

    grad = 0;
    int poz = v.size() - 1; // daca nu e niciun operator logic
    int ord, ordmax = -1;
    token op;
    vector<token> l, r;

    for(int i=0;i<v.size()-1;i++){

        token e = v[i];

        if(e.tip == PARANTEZA){
            if(e.val == "(")
                grad++;
            else
                grad--;
            continue;
        }

        if(e.tip == OPERATOR_LOGIC){
            if(grad > 0)
                continue;
            if(e.val == "&")
                ord = 0;
            if(e.val == "^")
                ord = 1;
            if(e.val == "|")
                ord = 2;
            if(ord > ordmax){
                ordmax = ord;
                poz = i;
                op = v[i];
            }
        }

    }

    for(int i=0;i<poz;i++)
        l.push_back(v[i]);
    for(int i=poz+1;i<v.size();i++)
        r.push_back(v[i]);

    sol -> t = op;
    sol -> left = parse_expresie_comparativa(l);
    sol -> right = parse_expresie_comparativa(r);

    if(l.empty())
        sol -> left = nullptr;
    if(r.empty())
        sol -> right = nullptr;

    return sol;

}

bool este_expresie_logica(vector<token> v){

    // to do

}

vector<token> get_line(int ind){

    // to do

}

ASTnode* parse_line(vector<token> v, int ind){

    /*
    citeste", "afiseaza", "daca",
    "cat_timp", "pentru", "executa",
     "continua", "operste
    */

    ASTnode *sol = new ASTnode(), *solaux;
    vector<token> vaux, vnext;

    if(v.empty())
        return sol;

    if(contine(v, "citeste") && v[0].val == "citeste"){
        if(v.size() >= 2 && v[0].val == "citeste" && v[1].tip == VARIABILA){
            sol->t = v[0];
            sol->left = new ASTnode(v[1]);
        }
        else{
            cout << "eroare citire\n";
            exit(0);
        }
        return sol;
    }
    if(contine(v, "afiseaza") && v[0].val == "afiseaza"){
        if(v.size() >= 2 && v[0].val == "afiseaza" && este_expresie(v,1,v.size())){
            sol->t = v[0];

            vaux.clear();
            for(int ii=1;ii<v.size();ii++)
                vaux.push_back(v[ii]);
            sol->left = parse_expresie_aritmetica(vaux);
        }
        else{
            cout << "eroare afisare\n";
            exit(0);
        }
        return sol;
    }
    // to do : de verificat daca cuvintele-cheie sunt pe pozitiile corecte
    if(contine(v, "daca")){

        // format : DACA conditie_logica ATUNCI
        //              cod
        //          SFARSIT DACA
        //          ALTFEL
        //              cod
        //          SFARSIT ALTFEL

        if(v[v.size()-1].tip != CUVANT_CHEIE || v[v.size()-1].val != "atunci"){
            cout << "eroare sintaxa daca\n";
            exit(0);
        }

        vaux = v;

        vaux.erase(vaux.begin() + vaux.size() - 1); // atunci
        vaux.erase(vaux.begin()); // daca

        int cnt = 1;
        int deschise = 1;

        if(este_expresie_logica(vaux)){

            sol -> t = v[0]; // daca
            sol -> left = parse_expresie_logica(vaux);

            solaux = sol;

            while(true){

                vnext = get_line(ind + cnt);
                cnt++;

                if(vnext.empty())
                    continue;

                if(vnext[0].tip == CUVANT_CHEIE && vnext[0].val == "sfarsit_daca")
                    deschise--;
                if(vnext[0].tip == CUVANT_CHEIE && vnext[0].val == "daca")
                    deschise++;

                if(deschise < 0){
                    cout << "eroare : if-uri neinchise\n";
                    exit(0);
                }
                if(deschise == 0){
                    break;
                }

                solaux -> next = parse_line(vnext, ind+cnt);
                solaux = solaux -> next;

            }

        }
        else{
            cout << "eroare sintaxa daca\n";
            exit(0);
        }

        return sol;
    }
    if(contine(v, "altfel")){

        return sol;
    }
    if(contine(v, "pentru")){

        return sol;
    }
    if(contine(v, "cat_timp")){

        return sol;
    }
    if(contine(v, "continua")){

        return sol;
    }
    if(contine(v, "opreste")){

        return sol;
    }

    return sol;

}

void afis(ASTnode* nod){

    if(nod == nullptr || nod->t.tip == UNKNOWN){
        cout << "-1\n";
        return;
    }

    cout << nod->t.tip << " " << nod->t.val << endl;
    afis(nod->left);
    afis(nod->right);

}


int32_t main(){

    vector<token> vec;
    //string s = "pentru i<-1,i != 11,i <- i+1 executa";
    string s = "afiseaza a + 2";

    vec = tokenize(s);

    for(token e : vec)
        cout << e.tip << " " << e.val << endl;
    cout << endl;

    ASTnode *nod;
    nod = parse_line(vec, 0);

    cout << "\nafis\n";
    afis(nod);

}
};

class token{
    public :

    tipToken tip; /// variabila, semn, numar, cuvant cheie
    string val;
    token(tipToken s1, string s2){
        tip = s1;
        val = s2;
    }
    token(){
        tip = UNKNOWN;
        val = "UNKNOWN";
    }
};

const vector<string> cuvinte_cheie = {"citeste", "afiseaza", "daca",
                                     "cat_timp", "pentru", "executa",
                                     "continua", "operste", "altfel",
                                     "atunci", "sfarsit_daca"}; // to do : completat!

const string operatori_aritmetici = "+*-:"; // to do
const string operatori_logici = "&|"; 
const string operatori_comparativi = "!=<>";
const string seperatori = ",;";

const string operatori_aritmetici_grad1 = "+-";
const string operatori_aritmetici_grad2 = "*:";

map<string, int> variabile;
map<string, bool> vazut_variabila;

vector<token> tokenize(string linie){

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

    int i=0;
    vector<token> sol;
    string variabila, expresie, s;

    while(i < linie.size()){

        token t;

        while(i<linie.size() && linie[i] == ' ')
            i++; // sterge spatiile de la inceput
        if(i >= linie.size())
            break;

        if(isalpha(linie[i])){

            s.clear();
            while(i<linie.size() && isalnum(linie[i])){
                s.push_back(linie[i]);
                i++;
            }

            if(find(cuvinte_cheie.begin(), cuvinte_cheie.end(), s) != cuvinte_cheie.end()){
                // cuvant cheie
                t.tip = CUVANT_CHEIE;
            }
            else{
                // variabila
                t.tip = VARIABILA;
            }
            t.val = s;

            sol.push_back(t);
            continue;

        }

        if(isdigit(linie[i])){

            s.clear();
            while(i<linie.size() && isdigit(linie[i])){
                s.push_back(linie[i]);
                i++;
            }

            t.tip = NUMAR;
            t.val = s;
            sol.push_back(t);

            continue;

        }

        if(i+1<linie.size() && linie[i] == '<' && linie[i+1] == '-'){

            t.tip = ATRIBUIRE;
            t.val = "<-"; // nu ar trebui sa fie nevoie
            sol.push_back(t);
            
            i += 2;
            continue;

        }

        if(linie[i] == '(' || linie[i] == ')'){

            t.tip = PARANTEZA;
            t.val.clear(); t.val.push_back(linie[i]);
            sol.push_back(t);

            i++;
            
            continue;
        }

        if(operatori_aritmetici.find(linie[i]) != std::string::npos){

            t.tip = OPERATOR_ARITMETIC;
            t.val.clear(); t.val.push_back(linie[i]);
            sol.push_back(t);

            i++;
            
            continue;

        }

        if(operatori_logici.find(linie[i]) != std::string::npos){

            t.tip = OPERATOR_LOGIC;
            t.val.clear(); t.val.push_back(linie[i]);
            sol.push_back(t);

            i++;
            
            continue;

        }

        if(operatori_comparativi.find(linie[i]) != std::string::npos){

            // !! poate fi <= , doua caractere

            s.clear();
            s.push_back(linie[i]);

            if(i+1<linie.size() && operatori_comparativi.find(linie[i+1]) != std::string::npos){
                s.push_back(linie[i+1]);
                i++;
            }

            t.tip = OPERATOR_COMPARATIV;
            t.val = s;
            sol.push_back(t);

            i++;
            
            continue;

        }       

        if(seperatori.find(linie[i]) != std::string::npos){

            t.tip = SEPARATOR;
            t.val.clear(); t.val.push_back(linie[i]);
            sol.push_back(t);

            i++;
            
            continue;

        }

        if(i+1 < linie.size() && linie[i] == '/' && linie[i+1] == '/'){
            // restu e comentat
            break;
        }
        
        t.tip = UNKNOWN;
        t.val.clear(); t.val.push_back(linie[i]);
        i++;
       
    }

    return sol;

}

//********** parser **********//

class ASTnode{

    public :
        token t;
        ASTnode *left;
        ASTnode *right;
        ASTnode *next;

    ASTnode(token tok){
        t = tok;
        left = nullptr;
        right = nullptr;
    }
    ASTnode(){
        left = nullptr;
        right = nullptr;
    }
};

bool contine(vector<token> v, string s){

    for(token e : v)
        if(e.val == s)
            return true;
    return false;

}

bool este_expresie(vector<token> v, int l, int r){

    // trebuie sa contina numai variabile, numere, operatori aritmetici sau paranteze

    if(l == r)
        return false; // empty

    for(int i = l;i < r;i++){
        token e = v[i];
        if(!(e.tip == VARIABILA || e.tip == NUMAR || e.tip == OPERATOR_ARITMETIC || e.tip == PARANTEZA))
            return false;
    
    }
    return true;

}

bool are_operator_aritmetic(vector<token> v){

    for(token e : v)
        if(e.tip == OPERATOR_ARITMETIC)
            return true;
    return false;

}

stack<int> stiva;
bool parantezat(vector<token> v, bool &corect){

    while(!stiva.empty())
        stiva.pop();

    corect = true;

    if(!(v.size() >= 2 && v[0].tip == PARANTEZA && v[0].val == "(" && v[v.size()-1].tip == PARANTEZA && v[v.size()-1].val == ")")){
        return false;
    }

    // verifica daca este ceva de genul (a+4-2*(2+1))
    for(int i=0;i<v.size()-1;i++){

        if(v[i].tip == PARANTEZA){

            if(v[i].val == "(")
                stiva.push(i);
            else{
                if(stiva.empty()){
                    // nu e corect parantezat
                    corect = false;
                    return true;
                }
                stiva.pop();
            }

        }

    }

    if(stiva.empty()){
        corect = false;
        return true;
    }

    int varf = stiva.top();
    stiva.pop();

    if(stiva.empty() && varf == 0)
        return true;
    if(!stiva.empty()){
        corect = false;
        return true;
    }
    return false;

}

ASTnode* parse_expresie_aritmetica(vector<token> v){

    for(token e : v) cout << e.val << " "; cout << endl;


    ASTnode* sol;
    vector<token> vaux;

    bool corect_parantezat;

    if(parantezat(v, corect_parantezat)){

        if(corect_parantezat == false){
            cout << "expresie gresit parantezata\n";
            exit(0);
        }

        cout << "a sters parantezele\n";
        v.erase(v.begin() + v.size() - 1);
        v.erase(v.begin() + 0);
    }

    if(!are_operator_aritmetic(v)){
        // un singur element

        if(v.size() > 1){
            cout << "eroare parsare expresie aritmetica\n";
            exit(0);
        }

        sol = new ASTnode(v[0]);
        return sol;

    }

    // luam operatorul cel mai putin semnificant si impartim in functie de el (la stanga si dreapa)

    int i, poz, grad, mini;

  

        grad = 0; // gradul de indentare in paranteze
        mini = INT_MAX;

        for(i=0;i<v.size();i++){

            if(v[i].tip == OPERATOR_ARITMETIC){

                if(operatori_aritmetici_grad1.find(v[i].val) != std::string::npos){
                    // + sau -, grad
                    if(grad == 0){
                        // trb verificat grad==0 pt cazul (a+b)*c
                        if(mini > grad){
                            mini = grad;
                            poz = i;
                        }
                    }
                }
                else{
                    // * sau :, grad+1
                    if(grad == 0){
                        if(mini > grad + 1){
                            mini = grad + 1;
                            poz = i;
                        }
                    }
                }

            }

            if(v[i].tip == PARANTEZA){

                if(v[i].val == "(")
                    grad++;
                else
                    grad--;

            }

        }

        if(grad != 0){
            cout << "eroare paranteze\n";
            exit(0);
        }

        /// impartim in funtie de poz
        sol = new ASTnode();
        sol -> t = v[poz]; // operatorul

        vaux.clear();
        for(i=0;i<poz;i++)
            vaux.push_back(v[i]);
        sol -> left = parse_expresie_aritmetica(vaux);

        vaux.clear();
        for(i=poz+1;i<v.size();i++)
            vaux.push_back(v[i]);
        sol -> right = parse_expresie_aritmetica(vaux);

    return sol;

}

ASTnode* parse_expresie_logica(vector<token> v){

    // to do

}

bool este_expresie_logica(vector<token> v){

    // to do

}

vector<token> get_line(int ind){

    // to do

}

ASTnode* parse_line(vector<token> v, int ind){

    /*
    citeste", "afiseaza", "daca",
    "cat_timp", "pentru", "executa",
     "continua", "operste
    */

    ASTnode *sol = new ASTnode(), *solaux;
    vector<token> vaux, vnext;

    if(v.empty())
        return sol;

    if(contine(v, "citeste") && v[0].val == "citeste"){
        if(v.size() >= 2 && v[0].val == "citeste" && v[1].tip == VARIABILA){
            sol->t = v[0];
            sol->left = new ASTnode(v[1]);
        }
        else{
            cout << "eroare citire\n";
            exit(0);
        }
        return sol;
    }
    if(contine(v, "afiseaza") && v[0].val == "afiseaza"){
        if(v.size() >= 2 && v[0].val == "afiseaza" && este_expresie(v,1,v.size())){
            sol->t = v[0];

            vaux.clear();
            for(int ii=1;ii<v.size();ii++)
                vaux.push_back(v[ii]);
            sol->left = parse_expresie_aritmetica(vaux);
        }
        else{
            cout << "eroare afisare\n";
            exit(0);
        }
        return sol;
    }
    // to do : de verificat daca cuvintele-cheie sunt pe pozitiile corecte
    if(contine(v, "daca")){

        // format : DACA conditie_logica ATUNCI
        //              cod
        //          SFARSIT DACA
        //          ALTFEL
        //              cod
        //          SFARSIT ALTFEL

        if(v[v.size()-1].tip != CUVANT_CHEIE || v[v.size()-1].val != "atunci"){
            cout << "eroare sintaxa daca\n";
            exit(0);
        }

        vaux = v;

        vaux.erase(vaux.begin() + vaux.size() - 1); // atunci
        vaux.erase(vaux.begin()); // daca

        int cnt = 1;
        int deschise = 1;

        if(este_expresie_logica(vaux)){

            sol -> t = v[0]; // daca
            sol -> left = parse_expresie_logica(vaux);

            solaux = sol;

            while(true){

                vnext = get_line(ind + cnt);
                cnt++;

                if(vnext.empty())
                    continue;

                if(vnext[0].tip == CUVANT_CHEIE && vnext[0].val == "sfarsit_daca")
                    deschise--;
                if(vnext[0].tip == CUVANT_CHEIE && vnext[0].val == "daca")
                    deschise++;

                if(deschise < 0){
                    cout << "eroare : if-uri neinchise\n";
                    exit(0);
                }

                solaux -> next = parse_line(vnext, ind+cnt);
                solaux = solaux -> next;

            }

        }
        else{
            cout << "eroare sintaxa daca\n";
            exit(0);
        }

        return sol;
    }
    if(contine(v, "altfel")){

        return sol;
    }
    if(contine(v, "pentru")){

        return sol;
    }
    if(contine(v, "cat_timp")){

        return sol;
    }
    if(contine(v, "continua")){

        return sol;
    }
    if(contine(v, "opreste")){

        return sol;
    }

    return sol;

}

void afis(ASTnode* nod){

    if(nod == nullptr || nod->t.tip == UNKNOWN){
        cout << "-1\n";
        return;
    }

    cout << nod->t.tip << " " << nod->t.val << endl;
    afis(nod->left);
    afis(nod->right);

}

int32_t main(){

    vector<token> vec;
    //string s = "pentru i<-1,i != 11,i <- i+1 executa";
    string s = "afiseaza a + 2";

    vec = tokenize(s);

    for(token e : vec)
        cout << e.tip << " " << e.val << endl;
    cout << endl;

    ASTnode *nod;
    nod = parse_line(vec);

    cout << "\nafis\n";
    afis(nod);

}
