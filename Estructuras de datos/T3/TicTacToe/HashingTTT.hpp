#include <string>
using namespace std;


#define VACIO "Vacio"

typedef string tipoClave; 

typedef int tipoInfo;



struct ranura{
    tipoClave clave;
    tipoInfo info;
};


class tHashing{

    private:

        int M; // Tamaño de la tabla hash.
        


        /*****
        * TipoFunción: p
        ******
        * Resumen Función:
        * Función de exploración que devuelve el valor de incremento para resolver colisiones en caso de colisión.
        ******
        * Input:
        * - tipoClave k: Clave para la cual se está resolviendo la colisión.
        * - int i: Número de intentos de la resolución de colisión.
        ******
        * Returns:
        * Entero: Valor de incremento para la resolución de colisiones.
        *****/

        int p(tipoClave k, int i){
            return i;
        }



        /*****
        * TipoFunción: haux
        ******
        * Resumen Función:
        * Función de dispersión auxiliar que calcula la posición de una clave en la tabla Hash.
        * Utiliza el método de dispersión para claves de tipo string o tipo int.
        ******
        * Input:
        * - string k: Clave de tipo string.
        ******
        * Returns:
        * Entero: Posición de la clave en la tabla Hash.
        ******
        * Input:
        * - int k: Clave de tipo int.
        ******
        * Returns:
        * Entero: Posición de la clave en la tabla Hash.
        *****/

        int haux(string k){ 

            int hash = 0;

            for (char c : k) {
                hash = (hash * 11) + c; 
            }

            return hash % M;
        }

        int haux(int k){
            return k % M;
        }

    public:


        /*****
        * TipoFunción: Constructor
        ******
        * Resumen Función:
        * Constructor de la clase tHashing que inicializa una tabla Hash con ranuras vacías.
        ******
        * Input:
        * - ranura HT[]: Arreglo de ranuras que actúa como la tabla Hash.
        * - int m: Tamaño de la tabla Hash.
        ******
        * Returns:
        * Ninguno.
        *****/

        tHashing(ranura HT[], int m){ 
    
            for(int i = 0; i < m; i++){
                HT[i].clave = VACIO;
            }

            M = m;
        }



        /*****
        * TipoFunción: Método
        ******
        * Resumen Función:
        * Inserta un par clave-información en la tabla Hash.
        ******
        * Input:
        * - ranura HT[]: Arreglo de ranuras que actúa como la tabla Hash.
        * - tipoClave k: Clave a insertar.
        * - tipoInfo I : Información asociada a la clave.
        ******
        * Returns:
        * Entero: 1 si la inserción fue exitosa, 0 si la clave ya existe en la tabla.
        *****/

        int hashInsert(ranura HT[], tipoClave k, tipoInfo I){

            int i, inicio;
            int pos = inicio = h(k);

            for(i = 1; HT[pos].clave != VACIO && HT[pos].clave != k; i++){
                pos = (inicio + p(k, i)) % M;
            }

            if (HT[pos].clave == k){
                return 0;
            }

            else{  
                HT[pos].clave = k;
                HT[pos].info = I;

                return 1;
            }

        }



        /*****
        * TipoFunción: Método
        ******
        * Resumen Función:
        * Elimina un elemento de la tabla Hash basado en su clave.
        ******
        * Input:
        * - ranura HT[]: Arreglo de ranuras que actúa como la tabla Hash.
        * - tipoClave k: Clave del elemento a eliminar.
        ******
        * Returns:
        * tipoInfo: Información asociada a la clave eliminada, o un valor nulo si la clave no existe.
        *****/

        tipoInfo hashDelete(ranura HT[], tipoClave k){
    
            int i, inicio;
            int pos = inicio = h(k);

            for(i = 1; HT[pos].clave != VACIO && HT[pos].clave != k; i++){

                pos = (inicio + p(k, i)) % M;

                if (i == M){ // Caso en que esté lleno y no encuentre la clave.
                    return tipoInfo();
                }
            }

            if (HT[pos].clave == k){ 

                tipoInfo I = HT[pos].info;
                HT[pos].clave = VACIO;
                return I;
            }

            else{ 
                return tipoInfo();
            }

        }



        /*****
        * TipoFunción: Método
        ******
        * Resumen Función:
        * Busca un elemento en la tabla Hash basada en su clave.
        ******
        * Input:
        * - ranura HT[]: Arreglo de ranuras que actúa como la tabla Hash.
        * - tipoClave k: Clave del elemento a buscar.
        ******
        * Returns:
        * tipoInfo: Información asociada a la clave buscada, o un valor nulo si la clave no existe.
        *****/

        tipoInfo hashSearch(ranura HT[], tipoClave k){

            int i, inicio;
            int pos = inicio = h(k);

             for(i = 1; HT[pos].clave != VACIO && HT[pos].clave != k; i++){
                pos = (inicio + p(k, i)) % M;

                if(i == M){
                    return tipoInfo();
                }
            }

            if (HT[pos].clave == k){
                return HT[pos].info;
            }

            else{
                return tipoInfo();
            }
        }



        /*****
        * TipoFunción: Método
        ******
        * Resumen Función:
        * Determina la posición inicial de una clave en la tabla Hash.
        ******
        * Input:
        * - tipoClave k: Clave a dispersar.
        ******
        * Returns:
        * Entero: Posición inicial de la clave en la tabla Hash.
        *****/

        int h(tipoClave k){
            return haux(k);
        }
};