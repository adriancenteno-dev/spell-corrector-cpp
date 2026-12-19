//*********************************************************
// Mètodes privats auxiliars
//*********************************************************
template <typename T>
void BST<T>::clear(Item *node) 
{
	if (node != nullptr) {
		clear(node->left);
		clear(node->right);
		delete node;
	}
}
//*********************************************************
template <typename T>
typename BST<T>::Item* BST<T>::insert(Item *node, vector<ParFreq> &v, int inici, int final)
{
	int mig = inici + (final - inici) / 2;
	if(inici <= final){ 
		// CD1: final i inici son iguals
        node = new Item(v[mig], nullptr, nullptr);
		node->left = insert(node, v, inici, mig-1);
		// HI: node->left conté el BST construit amb els elements
		// de v entre les posicions [inici] i [mig-1]
		// Fita: la distancia entre inici i mig-1
		node->right = insert(node, v, mig+1, final);
		// HI: node->right conté el BST construit amb els elements
		// de v entre les posicions [mig+1] i [final]
		// Fita: la distancia entre mig+1 i final
	}
	 else{
		node = nullptr;
	}
	return node;
}
//*********************************************************
template <typename T>
typename BST<T>::Item* BST<T>::find(Item *node, const T& d, bool found) const
{
    // CD1: l'arbre del p.i. és buit
    if(node != nullptr and not found){
        if(node->data.Paraula() == d.Paraula()){
			// CD2: el node actual es igual a d.
                found = true;
		}else{
			
            if(d.Paraula() < node->data.Paraula()){
                node = find(node->left, d, found);
                // HI: Retorna el node on es troba el valor d si als fills
				// esquerre de node es troba aquest valor, o un node buit
				// en cas contrari
                // Fita: la mida de la jerarquia de nodes apuntada per node->left
            } else{ // if(d.Paraula() > node->data.Paraula())
                node = find(node->right, d, found);
                // HI: Retorna el node on es troba el valor d si als fills
				// drets de node es troba aquest valor, o un node buit
				// en cas contrari
                // Fita: la mida de la jerarquia de nodes apuntada per node->right
            }
        }
    }
    return node;
}

template <typename T>
int BST<T>::find_Max_freq_aux(Item *node) const {
	int maxF = 0;
	if(node != nullptr){
		int max_actual = node->data.Frequencia();
		int max_e = find_Max_freq_aux(node->left);
		// HI: max_e conté el valor de la frequencia més gran
		// dins de la jerarquia de nodes apuntada per node->left
		// Fita: la mida de la jerarquia de nodes apuntada per node->left
		int max_d = find_Max_freq_aux(node->right);
		// HI: max_e conté el valor de la frequencia més gran
		// dins de la jerarquia de nodes apuntada per node->right
		// Fita: la mida de la jerarquia de nodes apuntada per node->right
		maxF = max(max_actual, max(max_e, max_d));
	}
	return maxF;
}



//*********************************************************
// Constructors
//*********************************************************
template <typename T>
BST<T>::BST() {
	root = nullptr;
}

//*********************************************************
// Destructor
//*********************************************************
template <typename T>
BST<T>::~BST() 
{ 
	clear(root); 
}

//*********************************************************
// Modificadors
//*********************************************************
template <typename T>
void BST<T>::insert(vector<ParFreq> &v){ 
	int n = v.size();
	root = insert(root, v, 0, n-1);
}

//*********************************************************
// Consultors
//*********************************************************
template <typename T>
pair<bool, T> BST<T>::find(const string &s) const{ 
	ParFreq d = ParFreq(s, 0);
	ParFreq empty;
	pair<bool, T> res = make_pair(false, empty);
	Item* node = find(root, d, false);
	if (node != nullptr and node->data.Paraula() == s) {
			res.first = true;
			res.second = node->data;
	}
	return res;
}

template <typename T>
int BST<T>::find_Max_freq() const {
	return find_Max_freq_aux(root);
}
