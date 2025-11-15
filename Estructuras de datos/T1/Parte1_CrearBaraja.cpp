#include<iostream>
#include<fstream>

/* Estructura Naipe:
Representa una carta (número, palo y color). */
struct Naipe{
    int numero; // Número del naipe (1 a 13)
    char palo;  // Palo del naipe (P, C, D o T)
    char color; // Color del naipe ('R' o 'N')
};

/*****
* Tipo de Función: Función
******
* Nombre de la Función: Crear_baraja
******
* Resumen Función: Crea una baraja completa de naipes (cartas) con la cantidad indicada, 
* asignando a cada carta su número (1-13), palo (P, C, D, T) y color correspondiente 
* ('R' para rojo o 'N' para negro).
******
* Input:
* unsigned short int n: Cantidad total de cartas a generar.
******
* Returns:
* Naipe*: Puntero al arreglo dinámico que contiene todas las cartas creadas.
*****/
Naipe *Crear_baraja(unsigned short int n){ 
    Naipe *baraja=new Naipe[n];
    int contador=1;
    char palo='P';
    for (int i=0; i<n; i++, contador ++){
        
        if (contador <= 13){
            
            baraja[i].numero=contador;
            baraja[i].palo=palo;
            
            if(baraja[i].palo == ('P')){
                
                baraja[i].color='N';
            }
            
            else if (baraja[i].palo == ('T')){
                
                baraja[i].color = 'N';
            }
            if(baraja[i].palo == ('D')){
                
                baraja[i].color='R';
            }
            
            else if (baraja[i].palo == ('C')){
                
                baraja[i].color = 'R';
            }
            }
 
        else{
            if (palo =='P'){
                palo='C';
            }
            else if(palo == 'C'){
                palo='D';
            }
            else if(palo == 'D'){
                palo='T';
            }
            i--;
            contador=0;
        }     
    }
    
    return baraja;
}

/*****
* Tipo de Función: Procedimiento
******
* Nombre de la Función: Crear_Archivo
******
* Resumen Función: Crea un archivo binario y escribe en él la cantidad total de cartas 
* y los datos de cada una de las estructuras Naipe generadas por la función Crear_baraja.
******
* Input:
* unsigned short int n: Cantidad de cartas.
* Naipe* baraja: Puntero al arreglo con las cartas creadas.
* std::string nombre: Nombre del archivo binario a crear.
******
* Returns:
* Ninguno.
*****/
void Crear_Archivo(unsigned short int n, Naipe * baraja, std::string nombre){
    
    std::fstream archivo(nombre,std::ios::app|std::ios::binary);
    archivo.write((char*)&n, sizeof(unsigned short int));
    archivo.write((char*)baraja, n * sizeof(Naipe));
    archivo.close();
}

/*****
* Tipo de Función: Principal (main)
******
* Nombre de la Función: main
******
* Resumen Función: Crea una baraja de 52 cartas, la guarda en un archivo binario llamado "baraja.dat",
* luego lee los datos del archivo y los muestra por pantalla.
******
* Input:
* Ninguno (solicita valores predefinidos dentro del código).
******
* Returns:
* int: Código de salida del programa (0 si finaliza correctamente).
*****/
int main(){
    unsigned short int cant=52;
    std::string nombre_archivo="baraja.dat";
    Naipe *Baraja=Crear_baraja(cant);
    Crear_Archivo(cant, Baraja, nombre_archivo);

    std::fstream arch(nombre_archivo, std::ios::in);
    Naipe arreglo[52];
    unsigned short int numero;
    while(arch.read((char*)&numero,sizeof(unsigned short int))){
        arch.read((char*)arreglo, 52*sizeof(Naipe));
    }
    std::cout << numero;
    for (int i=0;i<cant;i++){
        
        std::cout << arreglo[i].numero <<" " << arreglo[i].palo << " "<< arreglo[i].color<<"\n"; 

    }
    delete [] Baraja;
    return 0;
}