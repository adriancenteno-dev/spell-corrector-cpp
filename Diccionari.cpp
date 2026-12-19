#include "Diccionari.hpp"
#include <stdexcept>
using namespace std;

// IMPLEMENTACIÓ DE LA CLASSE Diccionari
// (implementació de tots els mètodes especificats en el fitxer Diccionari.hpp)

// ...
//*********************************************************
// Constructors
//*********************************************************
// Constructor per defecte.
// Pre: cert
// Post: el resultat és un diccionari (BST) buit.
Diccionari::Diccionari(){
}

// Constructor per còpia.
// Pre: cert
// Post: el resultat és un diccionari igual a dic.
Diccionari::Diccionari(const Diccionari &dic){
    diccionari = dic.diccionari;
}

// Pre: cert
// Post: el resultat és un diccionari igual a dic.
Diccionari& Diccionari::operator=(const Diccionari &dic){
    diccionari = dic.diccionari;
    return *this;
}
//...

//*********************************************************
// Destructor
//*********************************************************
// Pre: cert
// Post: esborra automàticament els objectes locals
// en sortir d’un àmbit de visibilitat.
Diccionari::~Diccionari(){
}
//...

//*********************************************************
// Modificadors
//*********************************************************

/* Pre: Cert */
/* Post: Si la paraula del parell rebut per  paràmetre no
apareixia ja al diccionari i no s'llegit per complet el archiu
amb les paraules a afegir a aquest (vector_ple = false), el parell
rebut per paràmetre s'ha insertat al vector que les conté; altrament,
si ja hem llegit totes les paraules del archiu, s'han inserit al BST del
diccionari.*/
void Diccionari::insereix(const ParFreq &pf, vector<ParFreq> &v_dic, bool vector_ple){  // inserció en el BST
    if(not vector_ple){
        if(not conte(pf.Paraula())){
            v_dic.push_back(pf);
        }
    } else{
        sort(v_dic.begin(), v_dic.end());
        diccionari.insert(v_dic);
    }
}

//*********************************************************
// Consultors
//*********************************************************

/* Pre:  Cert  */
/* Post: El resultat indica si el diccionari conté la
paraula rebuda per paràmetre */
bool Diccionari::conte(const string &paraula) const{ // cerca en el BST
    return diccionari.find(paraula).first;
}

/* Pre: La paraula rebuda per paràmetre està en el
diccionari */
/* Post: El resultat és la freqüència que apareix al
diccionari de la paraula rebuda per paràmetre */
int Diccionari::getFrequencia(const string &paraula) const{
    return diccionari.find(paraula).second.Frequencia();
}

//...
/* Pre: Cert */
/* Post: el resultat es la màxima frequencia que es pot trobar
al diccionari */
int Diccionari::find_Max_freq_dic() const{
    return diccionari.find_Max_freq();
}
//...

//*********************************************************
//Lectura i escriptura
//*********************************************************
// ...

//*********************************************************
/* Pre: Cert */
/* Post: Si el path rebut per paràmetre està associat a un
fitxer, llegeix el fitxer de parells (paraula, freqüència)
i omple el diccionari; altrament, mostra un missatge
d'error.*/
void Diccionari::llegeixDeFitxer(const string &path)
{
    ifstream fitxer(path);
    if (not fitxer.is_open()) {
        throw runtime_error("Error en obrir el fitxer-diccionari: " + path);
    }

    string paraula;
	int frequencia;
    ParFreq pf;
    vector<ParFreq> vector;
    while (fitxer >> paraula >> frequencia) {  // llegeix un parell (paraula, freq) per línia
        // Inv: vector conté tots els parells processats fins ara
        // Fita: quantitat de parells (paraula, frequencia) restants per processar al fitxer path
		pf = ParFreq(paraula, frequencia);
        insereix(pf, vector, false);       // suposa que el diccionari té definida l'operació insert
    }
    insereix(pf, vector, true);
}
//*********************************************************
// Mètodes privats auxiliars
//*********************************************************
