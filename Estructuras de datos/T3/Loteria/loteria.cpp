#include "HashingL.hpp"

#include <fstream>
#include <iostream>

using namespace std;

/*****
* Tipo de Función: Función Principal (main)
******
* Resumen Función:  Lee datos de un archivo y los almacena en una estructura de datos Hashing, 
pide valores de entrada y verifica si esos valores se encuentran en la estructura Hashing,
imprimiendo en pantalla distintos mensajes en caso de encontrar o no esos valores en el Hashing.
******
* Input:
* Ninguno (Los datos se leen desde un archivo "premios.txt").
******
* Returns:
* int, 0 si el programa se ejecuta con éxito.
*****/

int main(){

    int M;
    
    fstream fp;

    fp.open("premios.txt", ios::in);
    
    if(!fp.is_open()){
        cerr<<"Error"<<endl;
        exit(1);
    }


    fp >> M;

    ranura *HT = new ranura[M*2];
    tHashing h = tHashing(HT, M*2);

    tipoClave clave;
    tipoInfo info;

    for(int i = 1; i <= M; i++){
        fp >> clave;
        fp >> info;

        h.hashInsert(HT, clave, info);
    }

    int k;
    tipoClave nro;

    cout << "Cantidad participantes: ";
    cin >> k;


    tipoClave* personas = new tipoClave[k];

    for(int i = 0; i < k; i++){
        cin >> nro;
        personas[i] = nro;
    }

    cout << endl;

    tipoClave numero;
    tipoInfo inf;
    
    for(int i = 0; i<k; i++){
        
        numero = personas[i];
        inf = h.hashSearch(HT,numero);
         

        if(inf != tipoInfo()){
            cout << inf << "\n";
            inf = h.hashDelete(HT,numero);
        }
        
        else{
            cout << "No tiene premio \n";
        }  
    
    } 


    fp.close();
    delete [] personas; 
    delete [] HT; 
    
    return 0;
}