#include <iostream>

using namespace std;

typedef int tElem; // Crea un alias "tElem" para el tipo de dato entero (modificable).


// Estructura de datos que representa un nodo de la lista enlazada.

struct tNodo{
    tElem info;     // Almacena el contenido del nodo.
    tNodo* sig;     // Un puntero "sig" que apunta al siguiente nodo en la lista.
};


// Definición de la clase tLista que representa una lista.

class tLista{
    private:

        tNodo* head;     // Puntero al primer nodo de la lista.
        tNodo* tail;     // Puntero al último nodo de la lista.
        tNodo* curr;     // Puntero que indica la posición actual en la lista.
        int listSize;    // Almacena el número de elementos en la lista.
        int pos;         // Almacena la posición actual en la lista.
    

    public:


        /*****
        * Tipo de Función: Constructor
        ******
        * Resumen de la Función: Inicializa una instancia de la clase tLista.
        ******
        * Input:
        * Ninguno
        ******
        * Returns:
        * Ninguno
        *****/

        tLista(){
            head = tail = curr = new tNodo;
            listSize = pos = 0;
        }



        /*****
        * Tipo de Función: Destructor
        ******
        * Resumen de la Función: Libera la memoria de todos los nodos de la lista y destruye la instancia de la clase.
        ******
        * Input:
        * Ninguno
        ******
        * Returns:
        * Ninguno
        *****/

        ~tLista(){

           tNodo* actual = head;

           while (actual != nullptr){
                tNodo* next = actual->sig;

                if(curr == actual){
                    curr = nullptr;
                }

                delete actual;
                actual = next;
           }
        }
        


        /*****
        * Tipo de Función: Método
        ******
        * Resumen de la Función: Avanza al siguiente elemento en la lista.
        ******
        * Input:
        * Ninguno
        ******
        * Returns:
        * Ninguno
        *****/

        void next(){

            if(curr != tail){
                curr = curr->sig;
                pos++;
            }
        }   



        /*****
        * Tipo de Función: Método
        ******
        * Resumen de la Función: Retrocede al elemento anterior en la lista.
        ******
        * Input:
        * Ninguno
        ******
        * Returns:
        * Ninguno
        *****/

        void prev(){
            
            tNodo* aux;
            if (aux == head){
                return;
            }

            aux = head;
            while (aux->sig != curr){
                aux = aux->sig;
            }

            curr = aux;
            pos--;
        }



        /*****
        * Tipo de Función: Método
        ******
        * Resumen de la Función: Mueve el puntero "curr" al final de la lista.
        ******
        * Input:
        * Ninguno
        ******
        * Returns:
        * Ninguno
        *****/

        void moveToEnd(){ 
            curr = tail;
            pos = listSize;
        }



        /*****
        * Tipo de Función: Método
        ******
        * Resumen de la Función: Mueve el puntero "curr" al inicio de la lista.
        ******
        * Input:
        * Ninguno
        ******
        * Returns:
        * Ninguno
        *****/

        void moveToStart(){
            curr = head;
            pos = 0;
        }



        /*****
        * Tipo de Función: Método
        ******
        * Resumen de la Función: Mueve el puntero "curr" a una posición específica en la lista.
        ******
        * Input:
        * int posicion: La posición a la que se desea mover el puntero "curr".
        ******
        * Returns:
        * Ninguno
        *****/

        void movToPos(int posicion){

            int i;
            if (posicion < 0 || posicion > listSize) return;

            curr = head;
            pos = 0;
            for (i = 0; i < posicion; i++) {
                curr = curr->sig;
                pos++;
            }
        }
            


        /*****
        * Tipo de Función: Método
        ******
        * Resumen de la Función: Devuelve la longitud de la lista.
        ******
        * Input:
        * Ninguno
        ******
        * Returns:
        * int, la longitud de la lista.
        *****/
            
        int len(){ 
            return listSize;
        }



        /*****
        * Tipo de Función: Método
        ******
        * Resumen de la Función: Devuelve la posición actual del puntero "curr".
        ******
        * Input:
        * Ninguno
        ******
        * Returns:
        * int, la posición actual del puntero "curr".
        *****/

        int currpos(){
            return pos;
        }



        /*****
        * Tipo de Función: Método
        ******
        * Resumen de la Función: Devuelve el valor del elemento apuntado por "curr".
        ******
        * Input:
        * Ninguno
        ******
        * Returns:
        * tElem, el valor del elemento apuntado por "curr".
        *****/

        tElem getValue(){
            return curr->sig->info;
        }



        /*****
        * Tipo de Función: Método
        ******
        * Resumen de la Función: Inserta un elemento en la posición actual de "curr".
        ******
        * Input:
        * tElem item: El elemento a insertar en la lista.
        ******
        * Returns:
        * Ninguno
        *****/

        void insert(tElem item){ 

            tNodo* aux = curr->sig;
            curr->sig = new tNodo;
            curr->sig->sig = aux;
            curr->sig->info = item;

            if(curr == tail){
                tail = curr->sig;
            }

            listSize++;
        }



        /*****
        * Tipo de Función: Método
        ******
        * Resumen de la Función: Borra el elemento apuntado por "curr".
        ******
        * Input:
        * Ninguno
        ******
        * Returns:
        * Ninguno
        *****/

        void erase(){

            tNodo* aux = curr->sig;
            curr->sig = curr->sig->sig;
            delete aux;

            listSize--;
        }



        /*****
        * Tipo de Función: Método
        ******
        * Resumen de la Función: Agrega un elemento al final de la lista.
        ******
        * Input:
        * tElem item: El elemento a agregar al final de la lista.
        ******
        * Returns:
        * Ninguno
        *****/

        void append(tElem item){

            tail->sig = new tNodo;
            tail->sig->sig = nullptr;
            tail->sig->info = item;
            tail = tail->sig;

            listSize++;
        }



        /*****
        * Tipo de Función: Método
        ******
        * Resumen de la Función: Borra todos los elementos de la lista y reinicializa la lista.
        ******
        * Input:
        * Ninguno
        ******
        * Returns:
        * Ninguno
        *****/

        void clear(){

            tNodo* actual = head;
            while (actual != nullptr){
                tNodo* next = actual->sig;
                delete actual;
                actual = next;
            }

            head = tail = curr = new tNodo;
            listSize = pos = 0;

        }



        /*****
        * Tipo de Función: Método
        ******
        * Resumen de la Función: Imprime los elementos de la lista.
        ******
        * Input:
        * Ninguno
        ******
        * Returns:
        * Ninguno
        *****/

        void print(){

            cout << "{";

            tNodo* aux = head;
            while (aux->sig != nullptr){
                cout << aux->sig->info;

                if(aux->sig != tail){
                    cout <<", ";
                }

                aux = aux->sig;
            }

            cout << "}" ; 
        }

};

