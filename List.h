#ifndef LIST_H
#define LIST_H

template <typename T> //Le decimos a c++ que esta clase funcionará von un tipo de dato genértico T
		      //


class List {
	public: 
		//El 0 final convuerte estos metodos en virtuales puros 
		//
	
	virtual void insert(int pos, T e) = 0;
	virtual void append(T e) = 0; // añade ele elemento e al finalñ de la lista
	virtual void prepend(T e) = 0; // añade el elemento e al principio de la lista 
	virtual T remove(int pos) = 0; // elimina y devuelve el elemento de la posicion pos
	virtual T get(int pos) = 0;              // Lee y devuelve el elemento de la posición 'pos'.
        virtual int search(T e) = 0;             // Busca el elemento 'e' y devuelve su posición numérica.
        virtual bool empty() = 0;                // Devuelve 'true' si la lista está vacía.
        virtual int size() = 0; // devuelve el bumero total
				//
	

        virtual ~List() = default; 

};

#endif 
