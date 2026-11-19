#ifndef LISTARRAY_H
#define LISTARRAY_H

#include <ostream>
#include <stdexcept>
#include "List.h"

template <typename T>
class ListArray : public List<T> {
    private:
        T* arr;                         // Puntero al array dinámico en memoria
        int max;                        // Capacidad máxima actual del array
        int n;                          // Número de elementos almacenados actualmente
        static const int MINSIZE = 2;   // Tamaño mínimo inicial del array

        // Redimensiona el array dinámico cuando se llena o sobra demasiado espacio
        void resize(int new_size) {
            T* new_arr = new T[new_size];      
            for (int i = 0; i < n; i++) {
                new_arr[i] = arr[i];           
            }
            delete[] arr;                       
            arr = new_arr;                      
            max = new_size;                    
        }

    public:
        // constructor, reservamos memoria 
        ListArray() {
            max = MINSIZE;
            n = 0;
            arr = new T[max];
        }

        // destructor
        ~ListArray() override {	
            delete[] arr;
        }

        // inserta el elemento 'e' en la posición 'pos' 
        void insert(int pos, T e) override {
            if (pos < 0 || pos > n) {
                throw std::out_of_range("Posición inválida!");
            }
            if (n == max) {
                resize(max * 2);                // Duplica capacidad si está lleno
            }
            for (int i = n; i > pos; i--) {
                arr[i] = arr[i - 1];            // Desplºaza elementos a la derecha
            }
            arr[pos] = e;
            n++;
        }

        // Inserta al final de la lista
        void append(T e) override {
            insert(n, e);
        }

        // Inserta al principio de la lista
        void prepend(T e) override {
            insert(0, e);
        }

        // Elimina y devuelve el elemento en la posición 'pos'
        T remove(int pos) override {
            if (pos < 0 || pos >= n) {
                throw std::out_of_range("Posición inválida!");
            }
            T removed = arr[pos];
            for (int i = pos; i < n - 1; i++) {
                arr[i] = arr[i + 1];            // Desplaza elementos a la izquierda para tapar el hueco
            }
            n--;

            // Reduce capacidad a la mitad si está muy vacío
            if (n > 0 && n <= max / 4 && max / 2 >= MINSIZE) {
                resize(max / 2);
            }
            return removed;
        }

        // devuelve el elemento en la posición 'pos'
        T get(int pos) override {
            if (pos < 0 || pos >= n) {
                throw std::out_of_range("Posición inválida!");
            }
            return arr[pos];
        }

        // busca la primera ocurrencia de 'e' y devuelve su índice (o -1 si no está)
        int search(T e) override {
            for (int i = 0; i < n; i++) {
                if (arr[i] == e) {
                    return i;
                }
            }
            return -1;
        }

        // indica si la lista está vacía
        bool empty() override {
            return n == 0;
        }

        // devuelve el número de elementos de la lista
        int size() override {
            return n;
        }

        // sobrecarga del operador [] 
        T operator[](int pos) {
            return get(pos);
        }

        // sobrecarga del operador << para imprimir la lista con std::cout
        friend std::ostream& operator<<(std::ostream &out, ListArray<T> &list) {
            if (list.n == 0) {
                out << "[]";
            } else {
                out << "[\n";
                for (int i = 0; i < list.n; i++) {
                    out << "  " << list.arr[i] << "\n";
                }
                out << "]";
            }
            return out;
        }
};

#endif
