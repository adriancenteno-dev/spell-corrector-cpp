#ifndef PARFREQ_HPP
#define PARFREQ_HPP
#include <string>
using namespace std;

class ParFreq {
// Tipus de mòdul: dades
// Descripció del tipus: Representa una paraula amb la seva freqüència
//						d'aparició en un corpus gran. 

	public:
	
		// ESPECIFICACIÓ DE LA CLASSE ParFreq
		// (especificació Pre/Post de tots els mètodes)
	
	   //*********************************************************
	   // Constructors
	   //*********************************************************

	   // Constructor per defecte.
	   // Pre: cert
	   // Post: el resultat és una paraula igual a "" i amb frequencia
	   // 0.
	   ParFreq();

	   // Pre: cert
	   // Post: el resultat és una paraula igual a p amb frequencia f.
	   ParFreq(const string &p, int f);

	   // Constructor per còpia.
	   // Pre: cert
	   // Post: el resultat és una paraula igual a pf i amb la mateixa
	   // frequencia.
	   ParFreq(const ParFreq &pf);

	   // Pre: cert
	   // Post: el resultat es una paraula igual a pf i amb la mateixa
	   // frequencia.
	   ParFreq& operator=(const ParFreq &pf);


	   //...

	   //*********************************************************
	   // Destructor
	   //*********************************************************

	   // Pre: cert
	   // Post: esborra automàticament els objectes locals
	   // en sortir d’un àmbit de visibilitat.
	   ~ParFreq();

	   //...

   	   //*********************************************************
	   // Modificadors
	   //*********************************************************

	   // Pre: cert
	   // Post: la paraula del paràmetre implícit passa a ser "par"
	   void modificapar(const string &par);

	   // Pre: cert
	   // Post: la frequencia del paràmetre implícit passa a ser "freq"
	   void modificafreq(int freq);

	   //...

	   //*********************************************************
	   // Consultors
	   //*********************************************************

	   /* Pre: Cert */
	   /* Post: El resultat és la paraula del paràmetre implícit */
	   string Paraula() const;

	   /* Pre: Cert */
	   /* Post: El resultat és la freqüència del paràmetre implícit */
	   int Frequencia() const;

	   /* Pre:  Cert  */
	   /* Post: El resultat indica si la paraula del paràmetre implícit
		és igual a la paraula del parell rebut per paràmetre */
	   bool operator==(const ParFreq pf) const;

	   /* Pre:  Cert  */
	   /* Post: El resultat indica si la paraula del paràmetre implicit
	   	  es menor a la paraula del parell rebut per paràmetre */
		bool operator<(const ParFreq pf) const;
	   //...


	private:
		// IMPLEMENTACIÓ DE LA CLASSE ParFreq
		// (definició del nom i tipus de cada atribut)

		string par;
		int freq;

};
#endif
