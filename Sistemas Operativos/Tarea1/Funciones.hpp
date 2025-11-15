#include <iostream>
#include <fstream>
#include <unistd.h>
#include <limits.h>
#include <map>
#include <vector>
#include <sys/stat.h>
#include <string>

#include <dirent.h>
#include <cstdio>

using namespace std;
typedef map <string, vector<string>> map1; 

string limpiar(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    size_t end = str.find_last_not_of(" \t\n\r");
    return (start == std::string::npos || end == std::string::npos) ? "" : str.substr(start, end - start + 1);
}

/*
**
Entradas: No tiene.
**
**
Descripcion: Se crea un diccionario donde la llave corresponde al deporte y cada llave esta
asociado a una lista que contiene las categorias respectivas a ese deporte.
**
**
Salidas: Diccionario con deportes y sus categorias.
**
*/
map1 crear_mapa(){

    map1 deportes = {
        {"Atletismo", {"Carreras", "Saltos", "Lanzamientos", "Pruebas combinadas"}},
        {"Natacion", {"Estilos", "Distancias", "Relevos"}},
        {"Gimnasia", {"Gimnasia Artistica", "Gimnasia Ritmica", "Gimnasia en Trampolin"}},
        {"Ciclismo", {"Pista", "Ruta", "Mountain Bike", "BMX"}},
        {"Boxeo", {"Peso Ligero", "Peso Medio", "Peso Pesado"}},
        {"Levantamiento de Pesas", {"Peso Ligero", "Peso Medio", "Peso Pesado"}},
        {"Lucha", {"Estilos", "Peso Ligero", "Peso Medio", "Peso Pesado"}},
        {"Esgrima", {"Espada", "Florete", "Sable"}},
        {"Tiro con Arco", {"Individual", "Por equipos", "Mixto"}},
        {"Tenis", {"Singles", "Dobles"}}
    };
    return deportes;
}

/*
**
Entradas: No tiene.
**
**
Descripcion: Primero crea una carpeta llamada "Olimpicos", en esta se crearan todas
las carpetas de deportes, categorias, con medallas y sin medallas. Para generar esas carpetas
se recorre el diccionario hecho en crear_mapa() utilizando las llaves(deportes) para crear
las carpetas de deportes y las listas asociadas a las llaves para generar las carpetas de categorias,
a cada carpeta de categoria se le crean 2 subdirectorios, con medalla y sin medalla.
**
**
Salidas: No tiene.
**
*/
void crear_directorios(){

    string principal = "Olimpicos"; 

    if(mkdir(principal.c_str(),0755)==0){ 
        //cout<<"Directorio creado con exito" << endl;
    }
    else {
        perror("Error al crear el directorio");    
    }

    map1 deportes = crear_mapa(); 
    map1::iterator i; 

    for (i=deportes.begin(); i!=deportes.end(); i++){

        string dir = principal+"/"+i->first; 
        
        if(mkdir(dir.c_str(),0755)==0){
            //cout<<"Directorio "<<dir<< " creado con exito" << endl;
        }
        else {
            perror("Error al crear el directorio");    
        }

        vector<string> categorias = i->second;

        for (long unsigned int j = 0; j<categorias.size();j++){
            string categoria = categorias[j]; 
            string dir2=dir+"/"+categoria; 

            if(mkdir(dir2.c_str(),0755)==0){
                //cout<<"Directorio "<<dir<< " creado con exito" << endl;
            }
            else {
                perror("Error al crear el directorio");    
            }

            string ConMedalla=dir2+"/ConMedalla"; 
            string SinMedalla=dir2+"/SinMedalla"; 
            if(mkdir(ConMedalla.c_str(),0755)==0){
                //cout<<"Directorio "<<ConMedalla<< " creado con exito" << endl;
            }
            else {
                perror("Error al crear el directorio");    
            }
            if(mkdir(SinMedalla.c_str(),0755)==0){
                //cout<<"Directorio "<<SinMedalla<< " creado con exito" << endl;
            }
            else {
                perror("Error al crear el directorio");    
            }
        }
    }
}

/*
**
Entradas: ruta donde esta el .cpp y la de la carpeta de los .txt (Ambos Strings)
**
**
Descripcion: Va a la ruta donde se encuentran todos los .txt, una vez la abre empieza
a recorrer el directorio(obtiene los nombres de cada archivo). Ya con el nombre del archivo
se lee el mismo para ver hacia que carpeta se asigna el deportista, segun la informacion que se encuentre
en las lineas del .txt, a partir de se va armando la ruta. Una vez armada la ruta se mueve el archivo
mediante la funcion rename.
**
**
Salidas: No tiene
**
*/
void asignar_deportistas(string ruta_base, string ruta_deportistas){
    
    DIR * ruta;
    dirent * archivo;
    string nombre_archivo;
    string ruta_archivo;
    string ruta_nueva_base = ruta_base + "/" + "Olimpicos";
    int i;
    
    if(ruta = opendir(ruta_deportistas.c_str())){
        
        while(archivo = readdir(ruta)){
            nombre_archivo = archivo->d_name;

            if(nombre_archivo == "." || nombre_archivo == ".."){
            
                continue;
            }else{
            
                ruta_archivo = ruta_deportistas + "/" + nombre_archivo;
                //recorrer archivo para sacar nueva ruta
                ifstream deportista(ruta_archivo);
                if (!deportista.is_open()){
                    cout<<"El archivo "<< ruta_archivo<< " no se pudo abrir"<<endl;
                    continue;
                }
                string linea = "";
                string ruta_nueva = ruta_nueva_base;
                i = 1;
                while(getline(deportista, linea)){
                    linea = limpiar(linea);
                    if(i<=3){
                        
                        if(i ==3){
                            if (linea == "Oro"|| linea == "Plata"|| linea == "Bronce"){
                                linea = "ConMedalla";
                            }else{
                                linea = "SinMedalla";
                            }
                        }
                        ruta_nueva = ruta_nueva + "/" + linea;
                    }
                    else continue;
                    i +=1;
                }
                deportista.close();

                string ruta_vieja = ruta_deportistas + "/" + nombre_archivo;
                ruta_nueva = ruta_nueva + "/"+nombre_archivo;

                if(rename(ruta_vieja.c_str(), ruta_nueva.c_str())==0){
                    //cout<<nombre_archivo<<"Se movio existosamente"<<endl;
                }else{
                    cout<<"Error moviendo "<<nombre_archivo<<endl;
                }


            }
            
        }

    }
    closedir(ruta);
    cout<<"Operacion terminada"<<endl;
    return;
}
