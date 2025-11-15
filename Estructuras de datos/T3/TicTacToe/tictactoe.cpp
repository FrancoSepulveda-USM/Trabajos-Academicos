#include "HashingTTT.hpp"

#include <iostream>

using namespace std;

/*****
* Tipo de Función: Función Principal (main)
******
* Resumen Función: Función principal que gestiona la interacción con el usuario y la manipulación de una tabla hash para almacenar
* información sobre cuantas veces se repiten los tableros ingresados. Permite al usuario insertar estados finales de tableros, 
* y consultar la cantidad de repeticiones de un tablero en específico.
******
* Input:
* Ninguno.
******
* Returns:
* int, 0 si el programa se ejecuta con éxito.
*****/

int main(){
    
    int n; // Variable que me indicará la acción.

    cout << "Accion deseada: ";
    cin >> n; // Primer dato.


    ranura *HT = new ranura[100/* Modificable */];   //  Reserva memoria para una tabla hash (tamaño modificable).
    tHashing h = tHashing(HT, 100/* Modificable */); 

    tipoClave k, aux;
    tipoInfo count = 1; // Cantidad de repeticiones del tablero, será la informacion que estará dentro de las claves.

    int ext; // Verificará si la inserción será exitosa (1) o no (0).


    while(n != 3){

        if(n == 1){  
            
            for(int i = 1; i <= 3; i++){    // Representará al tablero como una clave (k).
                cin >> aux; 
                k = k + aux; 
            }


            ext = h.hashInsert(HT, k, count); // Inserta una nueva clave.

            // En caso de que no se inserte, es porque se repitio la clave (Tablero), por lo tanto, 
            if(ext == 0){   //la informacion respectiva tendrá que aumentar en 1.

                count = h.hashDelete(HT, k);    // Borra la clave para ingresar nueva información.
                count++;    // Aumenta en 1 la información asociada a la clave (número de repeticiones).

                count = h.hashInsert(HT, k, count); // Ya que se insertará correctamente, el contador volverá a 1.
                // Resetea el contador para nuevas inserciones.
            }
        }


        else if (n == 2){

            for(int i = 1; i <= 3; i++){    // Representa al tablero como una clave (k).
                cin >> aux; 
                k = k + aux; 
            }
            

            ext = h.hashInsert(HT, k, count);   
           

            if(ext == 0){   // Si la inserción no fué exitosa quiere decir que se encontró la partida e imprimirá la información asociada. 
                cout << h.hashSearch(HT, k) << endl;
            }

            else{   // En caso contario quiere decir que no estaba la clave, por lo tanto, imprimirá un "0" y se eliminará la inserción. 
                cout << "0" << endl;
                h.hashDelete(HT, k);
            }
        }


        k = ""; 


        cout << "Accion deseada: ";
        cin >> n;
    }

    delete [] HT;   // Libera la memoria asociada.
    return 0;   
}
