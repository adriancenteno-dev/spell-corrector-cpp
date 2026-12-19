#ifndef DICCIONARI_HPP
#define DICCIONARI_HPP
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <fstream>
#include "BST.hpp"
#include "ParFreq.hpp"
using namespace std;

class Diccionari {
// Tipus de mòdul: dades
// Descripció del tipus: Representa el conjunt d'entrades (paraules i freqüència)
//						d'un diccionari.
	
	public:
  	
	   //*********************************************************
	   // Constructors
	   //*********************************************************
	   // Constructor per defecte.
	   // Pre: cert
	   // Post: el resultat és un diccionari (BST) buit.
	   Diccionari();

	   // Constructor per còpia.
	   // Pre: cert
	   // Post: el resultat és un diccionari igual a dic.
	   Diccionari(const Diccionari &dic);

	   // Pre: cert
	   // Post: el resultat és un diccionari igual a dic.
	   Diccionari& operator=(const Diccionari &dic);
	   //...
	   
	   //*********************************************************
	   // Destructor
	   //*********************************************************
	   // Pre: cert
	   // Post: esborra automàticament els objectes locals
	   // en sortir d’un àmbit de visibilitat.
	   ~Diccionari();
	   //...
	 
   	   //*********************************************************
	   // Modificadors
	   //*********************************************************
	   
	   /* Pre: Cert */
	   /* Post: Si la paraula del parell rebut per  paràmetre no 
		apareixia ja al diccionari i no s'ha llegit per complet el archiu
		amb les paraules a afegir a aquest (vector_ple = false), el parell
		rebut per paràmetre s'ha insertat al vector que les conté; altrament,
		si ja hem llegit totes les paraules del archiu, s'han inserit al BST del
		diccionari.*/
	   void insereix(const ParFreq &pf, vector<ParFreq> &v_dic, bool vector_ple);  // inserció en el BST
	   
	   //*********************************************************
	   // Consultors
	   //*********************************************************
	   
	   /* Pre:  Cert  */
	   /* Post: El resultat indica si el diccionari conté la
	   paraula rebuda per paràmetre */	   
	   bool conte(const string &paraula) const; // cerca en el BST
	   
	   /* Pre: La paraula rebuda per paràmetre està en el
		diccionari */
	   /* Post: El resultat és la freqüència que apareix al
		diccionari de la paraula rebuda per paràmetre */	 
	   int getFrequencia(const string &paraula) const;
	   
	   //...
	   /* Pre: Cert */
	   /* Post: el resultat es la màxima frequencia que es pot trobar
		al diccionari  */
	   int find_Max_freq_dic() const;
	   //...
	   
	   //*********************************************************
	   //Lectura i escriptura
	   //*********************************************************
	   
	   /* Pre: Cert */
	   /* Post: Si el path rebut per paràmetre està associat a un
		fitxer, llegeix el fitxer de parells (paraula, freqüència)
		i omple el diccionari; altrament, mostra un missatge 
		d'error.*/
	   void llegeixDeFitxer(const string &path);
	  
	private:
	
		// IMPLEMENTACIÓ DE LA CLASSE Diccionari 
		// (definició del nom i tipus de cada atribut)
		// (poden definir-se mètodes privats que actuïn com a funcions auxiliars)
		BST<ParFreq> diccionari;

		//*********************************************************
		// Mètodes privats auxiliars
		//*********************************************************
};
#endif
