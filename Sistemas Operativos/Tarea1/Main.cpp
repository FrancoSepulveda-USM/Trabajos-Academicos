#include "Funciones.hpp"

//Hacer diccionario donde la clave sea el nombre del deporte y el contenido sea una lista o arreglo con los deportes.
int main (){
    //Forma de encontrar la ruta actual(getcwd para linux)
    char rutaActual[PATH_MAX];
    if (getcwd(rutaActual, sizeof(rutaActual)) != nullptr) {
        //cout << "La ruta actual es: " << rutaActual << endl;
    } else {
        cerr << "No se pudo obtener la ruta actual" << endl;
    }
    
    crear_directorios();
    crear_mapa();

    string carpeta;   
    cout<< "Digite el nombre del directorio donde se encuentran los deportistas: ";
    getline(cin,carpeta);

    string ruta_deportistas = string(rutaActual) + "/" + carpeta;

    asignar_deportistas(string(rutaActual),ruta_deportistas);




    return 0;
}