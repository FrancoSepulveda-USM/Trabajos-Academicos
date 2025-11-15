#include "tListadeLista.hpp" // Incluye el archivo de encabezado "tListadeLista.hpp".

using namespace std;

class DeBlock {

    private:

        int cant_elems;     // Almacena la cantidad de elementos en DeBlock.
        tListadeLista l;    // Una lista de listas para almacenar los elementos en bloques.
        tLista* arrayL;     // Un arreglo de listas para almacenar bloques.

    public:


        /*****
        * TipoFunción: Constructor
        ******
        * Resumen Función: Inicializa un objeto DeBlock con elementos, tamaño total y tamaño de bloque dados.
        * Calcula la cantidad de bloques necesarios y configura la estructura DeBlock.
        ******
        * Input:
        * tElem* elems: Un puntero al arreglo de elementos que se desea almacenar en DeBlock.
        * int n: El tamaño total de elementos.
        * int b: El tamaño de bloque deseado.
        ******
        * Returns: 
        * Ninguno (Constructor)
        *****/

        DeBlock(tElem* elems, int n, int b){
            
            int tam;
        
            if (n%b == 0){
                tam = n/b;
            }

            else{
                tam = (n/b) + 1;
            }

            arrayL = new tLista[tam]; 


            int c = 0;

            for (int i = 0; i < n; i++) {

                arrayL[c].append(elems[i]);
                
                if ((i + 1) % b == 0) {
                    l.appendList(arrayL[c++]);
                }
            }


            if (arrayL[c].len() > 0){
                l.appendList(arrayL[c++]); 
            }

            l.printLdL(); //Si desea imprimir el DeBlock inicial.
            cant_elems = n;
            
        }



        /*****
        * TipoFunción: Destructor
        ******
        * Resumen Función: Libera la memoria utilizada por el objeto DeBlock.
        ******
        * Input:
        * Ninguno.
        ******
        * Returns:
        * Ninguno (Destructor)
        *****/

        ~DeBlock(){ 
            delete [] arrayL;
        }



        /*****
        * Tipo de Función: Método
        ******
        * Resumen Función: Inserta un elemento en una posición específica en la estructura de datos DeBlock.
        ******
        * Input:
        * int pos: La posición en la que se desea insertar el elemento.
        * tElem elem: El elemento que se desea insertar.
        ******
        * Returns:
        * int, 1 si la inserción fue exitosa, 0 en caso contrario.
        *****/

        int insert(int pos, tElem elem){
            
            if (pos > (cant_elems + 1)){
                cout << "Posicion invalida" << endl;
                exit(1);
            }
            
            tLista* listAux; 
            int count = 0;
          
            for(l.moveListStart(); l.currList() < l.CantList(); l.nextList()){ 

                listAux = l.getList();
                
                for(listAux->moveToStart(); listAux->currpos() < listAux->len(); listAux->next()){ 

                    if (count == pos){
                        listAux->insert(elem);
                        cant_elems++;
                        return 1;
                    }

                    count++;

                    if(count == cant_elems){
                        listAux->append(elem);
                        cant_elems++;
                        return 1;
                    }

                }

            }
            
            return 0;
        }



        /*****
        * Tipo de Función: Método
        ******
        * Resumen Función: Obtiene el valor de un elemento en una posición específica en la estructura de datos DeBlock.
        ******
        * Input:
        * int pos: La posición del elemento que se desea obtener.
        ******
        * Returns:
        * tElem, el valor del elemento en la posición especificada.
        *****/

        tElem get_value(int pos){
            
            if (pos >= cant_elems){
                cout << "Posicion invalida" << endl;
                exit(1);
            }
        
            tLista* listAux;  
            tElem value;

            int count = 0;
            bool flag = false; 
            
            for(l.moveListStart(); l.currList() < l.CantList(); l.nextList()){ 

                listAux = l.getList();
                
                for(listAux->moveToStart(); listAux->currpos() < listAux->len(); listAux->next()){

                    if (count == pos){
                        value = listAux->getValue();

                        flag = true;
                        break;
                    }

                    count++;
                }


                if (flag){
                    break;
                }

            }

            return value;
        }



        /*****
        * Tipo de Función: Método
        ******
        * Resumen Función: Devuelve la cantidad total de elementos en la estructura de datos DeBlock.
        ******
        * Input:
        * Ninguno.
        ******
        * Returns:
        * int, la cantidad total de elementos en DeBlock.
        *****/

        int length(){
            return cant_elems;
        }

        void printB(){
            return l.printLdL();
        }
        
};
