#include "Corrector.hpp"
using namespace std;

// IMPLEMENTACIÓ DE LA CLASSE Corrector
// (implementació de tots els mètodes especificats en el fitxer Corrector.hpp)

// ...
//*********************************************************
// Mètodes privats auxiliars
//*********************************************************

/* Pre: Cert */
/* Post: El resultat es la paraula trobada al diccionari p.i amb major frequencia
donada per fer inserció, substitució, substracció i transposició de caracters al
string paraula. En cas de no trobar cap, aquest serà un ParFreq amb paraula buida
i frequencia 0.*/
ParFreq Corrector::Paraula_Corr(const string &paraula){
	char c;
	int mida = paraula.size();
	int max_freq = 0;
	string p_candidata_ins;
	string p_candidata_esb;
	string p_candidata_sub;
	string p_candidata_tra;
	ParFreq candidata_max;
	int max_freq_dic = diccionari_corr.find_Max_freq_dic();
	for (int i = 0; i < mida and max_freq < max_freq_dic; ++i) {
		// Inv: hem analitzat totes les posibilitats de inserció (menys al final del string), substitució,
		// esborrar i transposar caracters en i posicions en total a paraula, sempre i quan no trobem la
		// paraula amb maxima frequencia al diccionari
		// Fita: distancia entre i i mida
		p_candidata_esb = paraula;
		p_candidata_esb.erase(i, 1);

		p_candidata_tra = paraula;
		p_candidata_tra.erase(i, 1);
		if (i < mida-1) p_candidata_tra.insert(i+1, 1, paraula[i]);
		else p_candidata_tra.push_back(paraula[i]);

		c = 'a';
		while(c < 123 and max_freq < max_freq_dic){
			// Inv: hem analitzat totes les posibilitats de inserció (menys al final del string), substitució,
			// esborrar i transposar caracters pels previs a c (en ascii entre a i z) a la posició i de paraula,
			// sempre i quan no trobem la paraula amb maxima frequencia al diccionari
			// Fita: distancia entre c (ascii) i 123
			p_candidata_ins = paraula;
			p_candidata_ins.insert(i, 1, c);

			p_candidata_sub = paraula;
			p_candidata_sub.erase(i, 1);
			p_candidata_sub.insert(i, 1, c);

			if(diccionari_corr.conte(p_candidata_ins)){  // Si la paraula es troba al diccionari, comproba si és màxima en frequencia
				tractament_conte(p_candidata_ins, max_freq, candidata_max);
			}

			if(p_candidata_sub != p_candidata_tra){ // No volem processar paraules ja cercades
				if(diccionari_corr.conte(p_candidata_sub)){
					tractament_conte(p_candidata_sub, max_freq, candidata_max);
				}
			}
			++c;
		}
		if(diccionari_corr.conte(p_candidata_esb)){
				tractament_conte(p_candidata_esb, max_freq, candidata_max);
		}

		if(diccionari_corr.conte(p_candidata_tra)){
			tractament_conte(p_candidata_tra, max_freq, candidata_max);
		}
	}
	c = 'a';
	while(c < 123 and max_freq < max_freq_dic){ 	// Tractament per insertar caracter al final de paraula
		// Inv: hem analitzat totes les posibilitats de inserció al final de paraula
		// pels caracters previs a c (en ascii entre a i z), sempre i quan no trobem
		// la paraula amb maxima frequencia al diccionari.
		// Fita: distancia entre c (ascii) i 123
		p_candidata_ins = paraula;
		p_candidata_ins.insert(mida, 1, c);
		if(diccionari_corr.conte(p_candidata_ins)){
			tractament_conte(p_candidata_ins, max_freq, candidata_max);
		}
		++c;
	}
	return candidata_max;
}

/* Pre: p_candidata es troba al diccionari p.i. */
/* Post: Si la frequencia de p_candidata al diccionari p.i. es major a la max_freq
actual, aquesta es torna la nova max_freq, altrament, no es canvia res.*/
void Corrector::tractament_conte(const string &p_candidata, int &max_freq, ParFreq &candidata_max){
	int freq_actual = diccionari_corr.getFrequencia(p_candidata);
	if(freq_actual > max_freq){
		max_freq = freq_actual;
		candidata_max = ParFreq(p_candidata, max_freq);
	}
}

//*********************************************************
// Constructors
//*********************************************************

/* Pre: Cert */
/* Post: Si rutaDiccionari està associat a un fitxer, llegeix
	les entrades del fitxer i omple el diccionari del corrector
	que crea; altrament, mostra un missatge d'error */
Corrector::Corrector(const string &rutaDiccionari){   // carrega el diccionari (BST)
	diccionari_corr.llegeixDeFitxer(rutaDiccionari);
}

//*********************************************************
// Modificadors
//*********************************************************

/* Pre: Cert */
/* Post: Si rutaInput està associat a un fitxer, llegeix el
	text del fitxer línia a línia, corregeix cadascuna de les
	paraules de cada línia, les escriu al fitxer associat a
	rutaOutput i escriu al fitxer associat a rutaLog els canvis
	que hagi fet; altrament, mostra un missatge d'error */
void Corrector::processaText(const string &rutaInput, const string &rutaOutput, const string &rutaLog){
	ifstream finp(rutaInput);
	ofstream Output(rutaOutput);
	ofstream log(rutaLog);
	log.close();
		string linea;
		bool primer = true;
		while(getline(finp, linea)){		// LLegeix el contingut de el fitxer associat a rutaInput
			// Inv: El fitxer de sortida Output conté totes les línies (correctament processades)
			// anteriors a la línia actual, ja sigui tal qual o corregides segons el diccionari.
			// Fita: la quantitat de linies restants per llegir a l'archiu finp
			istringstream ss(linea);
			string paraula;
			primer = true;
			while(ss >> paraula){
				// Inv: Output conté totes les paraules processades (corregides o no) fins a la posició
				// actual dins la línia.
				// Fita: la cuantitat de strings restants per llegir a la linea actual
				string par_aux = paraula;
				string signe = "";
				int n = par_aux.size();
				if(par_aux[n-1] == '.' or par_aux[n-1] == ',' or par_aux[n-1] == '!' or par_aux[n-1] == '?' or par_aux[n-1] == ';' ) {
					signe = par_aux[n-1];
					par_aux.pop_back();
				}
				if(not diccionari_corr.conte(par_aux)){		// Tractament si la palabra no esta al diccionari
					bool trobat = true;
					ParFreq Par_max = Paraula_Corr(par_aux);
					if (Par_max.Frequencia() == 0) trobat = false;
					if (trobat == true) {	// Si existeix una paraula corregida que es troba al diccionari
						if (primer == true)  {
							Output << Par_max.Paraula() + signe;
							primer = false;
						}
						else Output << " " << Par_max.Paraula() + signe;
						
						bolcaRegistre(rutaLog, par_aux, Par_max.Paraula());
					}
					else {
						if (primer == true) {
							Output << par_aux + signe;
							primer = false;
						}
						else Output << " " << par_aux + signe;
					}
				}
				else {		// Tractament si la palabra es troba al diccionari
					if (primer == true) {
						Output << par_aux + signe;
						primer = false;
					}
					else Output << " " << par_aux + signe;
				}
			}
			Output << endl;
		}
		Output.close();
		finp.close();
}		

//...



//*********************************************************
//Lectura i escriptura
//*********************************************************

//*********************************************************
/* Pre: Cert */
/* Post: S'han escrit al fitxer associat a rutaLog totes
les correccions fetes al text d'entrada sent el format de
cada línia paraula_original -> paraula_corregida */
void Corrector::bolcaRegistre(const string &rutaLog, const string &paraula, const string &paraula_cor){
    ofstream fitxerLog(rutaLog, std::ios_base::app);
	fitxerLog << paraula << " -> " << paraula_cor << endl;
}
	
//*********************************************************
