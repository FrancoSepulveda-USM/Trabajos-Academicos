#include "tLista.hpp" // Incluye el archivo de encabezado de la clase tLista.

using namespace std;


// Definición de una estructura tNodoLista que contiene un puntero a una lista (tLista).
// Esta estructura se utilizará en la lista de listas (tListadeLista).

struct tNodoLista{
    tLista* list;   // Puntero a una lista.
    tNodoLista* sig;    // Puntero al siguiente nodo en la lista.
};


// Definición de la clase tListadeLista que representa una lista de listas.

class tListadeLista{

    private:

        tNodoLista* head;      // Puntero al primer nodo de la lista de listas.
        tNodoLista* tail;      // Puntero al último nodo de la lista de listas.
        tNodoLista* curr;      // Puntero al nodo actual.
        unsigned int pos;       // Posición actual en la lista de listas.
        unsigned int listSize;  // Cantidad de listas en la lista de listas.

    public:


        /*****
        * Tipo de Función: Constructor
        ******
        * Resumen de la Función: Inicializa una instancia de la clase tListadeLista.
        ******
        * Input:
        * Ninguno
        ******
        * Returns:
        * Ninguno
        *****/

        tListadeLista(){
            head = tail = curr = new tNodoLista;
            pos = listSize = 0;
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
        
        ~tListadeLista(){
            tNodoLista* nodo = head;

            while(nodo != nullptr){
                tNodoLista* next = nodo->sig;

                if (nodo == curr){
                    curr = nullptr;
                }

                delete nodo;
                nodo = next;
            }
        }
        


        /*****
        * Tipo de Función: Método
        ******
        * Resumen de la Función: Avanza al siguiente nodo (lista) en la lista de listas.
        ******
        * Input:
        * Ninguno
        ******
        * Returns:
        * Ninguno
        *****/

        void nextList(){    
            if (curr != tail){
                curr = curr->sig;
                pos++;
            }
        }



        /*****
        * Tipo de Función: Método
        ******
        * Resumen de la Función: Mueve el puntero actual al inicio de la lista de listas.
        ******
        * Input:
        * Ninguno
        ******
        * Returns:
        * Ninguno
        *****/

        void moveListStart(){
            curr = head;
            pos = 0;
        }
        


        /*****
        * Tipo de Función: Método
        ******
        * Resumen de la Función: Devuelve la posición actual en la lista de listas.
        ******
        * Input:
        * Ninguno
        ******
        * Returns:
        * int, la posición actual en la lista de listas.
        *****/

        int currList(){
            return pos;
        }



        /*****
        * Tipo de Función: Método
        ******
        * Resumen de la Función: Obtiene un puntero a la lista actual.
        ******
        * Input:
        * Ninguno
        ******
        * Returns:
        * tLista*, un puntero a la lista actual.
        *****/

        tLista* getList(){ 
            return curr->sig->list;
        }



        /*****
        * Tipo de Función: Método
        ******
        * Resumen de la Función: Agrega una lista (tLista) a la lista de listas.
        ******
        * Input:
        * tLista &l: La lista que se va a agregar.
        ******
        * Returns:
        * Ninguno
        *****/

        void appendList(tLista &l){ 
        
            tNodoLista* aux = new tNodoLista;
            aux->list = &l;
            aux->sig = nullptr;

            tail->sig = aux;
            tail = aux;

            listSize++;
        }
        


        /*****
        * Tipo de Función: Método
        ******
        * Resumen de la Función: Obtiene la cantidad de listas en la lista de listas.
        ******
        * Input:
        * Ninguno
        ******
        * Returns:
        * int, la cantidad de listas en la lista de listas.
        *****/

        int CantList(){
            return listSize;
        }
        


        /*****
        * Tipo de Función: Método
        ******
        * Resumen de la Función: Imprime la lista de listas.
        ******
        * Input:
        * Ninguno
        ******
        * Returns:
        * Ninguno
        *****/

        void printLdL(){

            cout << "{";

            tNodoLista* aux = head;
            tLista* listAux;

            for(unsigned int i = 0; i < listSize; i++){
                
                listAux = (aux->sig->list);
                listAux->print();

                if(aux->sig != tail){
                    cout << ", ";
                }

                aux = aux->sig;
            }

            cout << "}" << endl;
        }

};