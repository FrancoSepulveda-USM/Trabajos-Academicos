#include <iostream>
#include <fstream>
#include <string>

#include "DeBlock.hpp"

using namespace std;

/*****
* Tipo de Función: Función Principal (main)
******
* Resumen Función: Lee datos de un archivo, crea un objeto DeBlock, y realiza operaciones en DeBlock según las instrucciones del archivo.
******
* Input:
* Ninguno (Los datos se leen desde un archivo "pruebas.txt").
******
* Returns:
* int, 0 si el programa se ejecuta con éxito.
*****/

int main(){

    ifstream f;

    f.open("pruebas.txt");

    if (!f.is_open()) {
        cout << "Error al abrir el archivo." << endl;
        exit(1);
    }


    int n, b;
    f >> n; 
    f >> b;
    
    tElem elem;
    tElem* elems = new tElem[n];

    for (int i = 0; i < n; i++){
        f >> elem;
        elems[i] = elem;
    }
    
    DeBlock deBlock = DeBlock(elems, n, b);


    int q;
    f >> q;

    string op;
    tElem elemento;
    int pos;

    for (int i = 0; i < q; i++){

        f >> op;

        if (op == "I"){
            f >> pos;
            f >> elemento;
            cout << deBlock.insert(pos, elemento) << endl;
        }

        else if (op == "G"){
            f >> pos;
            cout << deBlock.get_value(pos) << endl; 
        }

        else if (op == "L") {
            cout << deBlock.length() << endl;
        }
        cout << "\nEstado actual del DeBlock:" << endl;
        deBlock.printB();
    }
    
    f.close();
    delete [] elems;

    return 0;
}