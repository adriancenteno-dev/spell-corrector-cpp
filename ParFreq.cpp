#include "ParFreq.hpp"
using namespace std;

// IMPLEMENTACIÓ DE LA CLASSE ParFreq
// (implementació de tots els mètodes especificats en el fitxer ParFreq.hpp)

// ...
//*********************************************************
// Constructors
//*********************************************************

// Constructor per defecte.
// Pre: cert
// Post: el resultat és una paraula igual a "" i amb frequencia 0.
ParFreq::ParFreq(){
    par = "";
    freq = 0;
}

// Pre: cert
// Post: el resultat és una paraula igual a p amb frequencia f.
ParFreq::ParFreq(const string &p, int f){
    par = p;
    freq = f;
}

// Constructor per còpia.
// Pre: cert
// Post: el resultat és una paraula igual a pf i amb la mateixa
// frequencia.
ParFreq::ParFreq(const ParFreq &pf){
    par = pf.par;
    freq = pf.freq;
}

// Pre: cert
// Post: el resultat es una paraula igual a pf i amb la mateixa
// frequencia.
ParFreq& ParFreq::operator=(const ParFreq &pf){
    par = pf.par;
    freq = pf.freq;
    return *this;
}
//...

//*********************************************************
// Destructor
//*********************************************************
// Pre: cert
// Post: esborra automàticament els objectes locals
// en sortir d’un àmbit de visibilitat.
ParFreq::~ParFreq(){
}
//...

//*********************************************************
// Modificadors
//*********************************************************

// Pre: cert
// Post: la paraula del paràmetre implícit passa a ser par
void ParFreq::modificapar(const string &par){
    this->par = par;
}

// Pre: cert
// Post: la frequencia del paràmetre implícit passa a ser freq
void ParFreq::modificafreq(int freq){
    this->freq = freq;
}

//...

//*********************************************************
// Consultors
//*********************************************************

/* Pre: Cert */
/* Post: El resultat és la paraula del paràmetre implícit */
string ParFreq::Paraula() const{
    return par;
}

/* Pre: Cert */
/* Post: El resultat és la freqüència del paràmetre implícit */
int ParFreq::Frequencia() const{
    return freq;
}

/* Pre:  Cert  */
/* Post: El resultat indica si la paraula del paràmetre implícit
és igual a la paraula del parell rebut per paràmetre */
bool ParFreq::operator==(const ParFreq pf) const{
    return par == pf.par;
}

/* Pre:  Cert  */
/* Post: El resultat indica si la paraula del paràmetre implícit
és menor a la paraula del parell rebut per paràmetre */
bool ParFreq::operator<(const ParFreq pf) const {
    return this->par < pf.par;
}

// ...
