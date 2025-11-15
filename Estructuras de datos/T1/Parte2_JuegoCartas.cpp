#include<iostream>
#include<random>
#include<fstream>

/* Estructura Naipe:
Representa una carta (número, palo y color). */
struct Naipe{
    int numero; 
    char palo;
    char color;
};

/*****
* Tipo de Función: Procedimiento
******
* Nombre de la Función: Crear_Archivo
******
* Resumen Función: Crea un archivo de texto vacío asociado al tipo de juego seleccionado (Póker, Canasta o Brisca),
* incluyendo en el nombre del archivo la cantidad de jugadores indicada.
******
* Input:
* std::string cantidad: Cantidad de jugadores en el juego.
* unsigned short int opc: Opción que indica el tipo de juego (1 = Póker, 2 = Canasta, 3 = Brisca).
******
* Returns:
* Ninguno.
*****/
void Crear_Archivo(std::string cantidad, unsigned short int opc){   
    if (opc == 1){
        std::string tipo="Póker";
        tipo+=cantidad;
        
        std::fstream archivo(tipo+".txt",std::ios::app);
        archivo.close(); 
    }
    else if (opc==2){
        std::string tipo="Canasta";
        tipo+=cantidad;
        
        std::fstream archivo(tipo+".txt",std::ios::app);
        archivo.close();
    }
    else if(opc==3){
        std::string tipo="Brisca";
        tipo+=cantidad;
        
        std::fstream archivo(tipo+".txt",std::ios::app);
        archivo.close();
    }

}

/*****
* Tipo de Función: Procedimiento
******
* Nombre de la Función: Repartir_Cartas
******
* Resumen Función: Genera y reparte cartas aleatorias a cada jugador según el tipo de juego y número de jugadores indicado.
* Evita la repetición de cartas mediante verificación interna y escribe los resultados en un archivo de texto.
* Finalmente, muestra por consola la cantidad total de cartas rojas y negras repartidas.
******
* Input:
* std::string cantidad: Cantidad de jugadores en formato string.
* unsigned short int opc: Tipo de juego (1 = Póker, 2 = Canasta, 3 = Brisca).
* Naipe* cartas: Arreglo de estructuras Naipe que contiene la baraja completa leída desde un archivo binario.
* unsigned short int ncartas: Número total de cartas disponibles en la baraja.
******
* Returns:
* Ninguno.
*****/
void Repartir_Cartas(std::string cantidad, unsigned short int opc, 
Naipe *cartas, unsigned short int ncartas){
    std::random_device rd;
        std::mt19937 generator(rd());
        std::uniform_int_distribution<short> distribution(1, 52); //Esto permite escoger un numero aleatorio entre 1 y 52//
    
    
    bool repetida = false;
    // --------------------------------------------------
    // CASO 1: JUEGO DE PÓKER
    // --------------------------------------------------
    if (opc == 1){
        if(std::stoi(cantidad)>=2 && std::stoi(cantidad)<=7){
            short contadorR=0;
            short contadorN=0;
        
            short numeros_escritos[35];//arreglo donde se anotan los numeros salidos al azar//
            short rellenar=0; //me servira para avanzar por las celdas del arreglo numeros_escritos//
            std::string tipo="Póker";
            tipo+=cantidad;
        
            std::ofstream archivo(tipo+".txt");//creo el archivo con su respectivo nombre//
            if (!archivo.is_open()){
            std::cerr << "No se pudo abrir el archivo " << tipo <<".txt";
            exit(1);
            }
            for (int i=0;i<std::stoi(cantidad);i++){ //std::stoi cambia el string a un entero; se repite la cantidad de "jugadores" veces//
        
                for(int j=0;j<5;j++,rellenar++){//para cada jugador saca 5 cartas//

                    short numero_aleatorio=distribution(generator);
                    numeros_escritos[rellenar]=numero_aleatorio;

                    for (int t=0;t<rellenar; t++){
                        if (numeros_escritos[t]==numero_aleatorio){
                            repetida=true;
                            break;
                    }
                    }             
                    if(repetida==false){
                        archivo << numero_aleatorio << " ";
                    }
                    else{
                        repetida=false;
                        j--; //para asegurar que se escriban 5 cartas dentro del archivo//
                        rellenar--;//para no intentar acceder a una celda mayor a numeros_escritos[35], esto puede generar fuga de memoria//
                    } 
                }
                archivo << std::endl;
        }
            archivo.close();
        
            short numero;
        
            std::ifstream archivol(tipo+".txt");
            if (!archivol.is_open()){
            std::cerr << "No se pudo abrir el archivo " << tipo <<".txt";
            exit(1);
            }
            for (int k=0;k<(5*std::stoi(cantidad));k++){
                archivol>>numero;
                if (cartas[numero-1].color=='R'){
                    contadorR++;
                }
                else if(cartas[numero-1].color=='N'){
                    contadorN++;
                }
            }
            archivol.close();
            std::cout << "Cantidad de tarjetas Rojas: " << contadorR <<std::endl;
            std::cout << "Cantidad de tarjetas Negras: " << contadorN <<std::endl;
        }  
        else{
            std::cout << "Cantidad de jugadores no valido! \n";
        } 
    }
    // --------------------------------------------------
    // CASO 2: JUEGO DE CANASTA
    // --------------------------------------------------
    else if (opc==2){
        if(std::stoi(cantidad)<=6 && std::stoi(cantidad)>=2){
        short contadorN=0;
        short contadorR=0;
        std::string tipo="Canasta";
        tipo+=cantidad;
        short rellenar=0;
        unsigned short contador=0; //cuando sea 2, no se permiten numeros repetidos//
        short numeros_escritos[90];

        std::ofstream archivo(tipo+".txt");
        if (!archivo.is_open()){
        std::cerr << "No se pudo abrir el archivo " << tipo <<".txt";
        exit(1);
        }
        
        for (int i=0;i<std::stoi(cantidad);i++){ //std::stoi cambia el string a un entero//
            
            for(int j=0;j<15;j++,rellenar++){
                
                int numero_aleatorio=distribution(generator);
                numeros_escritos[rellenar]=numero_aleatorio;
                
                for(int t=0; t<rellenar; t++){ //recorro los numeros elegidos//
                    
                    if(numero_aleatorio==numeros_escritos[t]){ 
                        contador++; //indica cuantas veces se repitio el nro//
                    }
                }
                if (contador <= 1){ //1 repeticion o ninguna//
                    
                    if (cartas[numero_aleatorio-1].color=='R'){
                        contadorR++;
                        
                    }
                    else if(cartas[numero_aleatorio-1].color=='N'){
                        contadorN++;
                        
                    }
                    archivo << numero_aleatorio << " ";  //el archivo puede escribir el numero//
                    
                }

                else{
                    j--; //hago de nuevo el buqle sin haber imprimido nada//
                    rellenar--; //para no tener fugas de memoria//
                    contador=0; //reinicio el contador para el proximo numero//
                }
            } 
            archivo << std::endl; 
        }
        std::cout << "Cantidad de tarjetas Rojas: " << contadorR <<std::endl;
        std::cout << "Cantidad de tarjetas Negras: " << contadorN <<std::endl;
        archivo.close();
        }
        else{
            std::cout<<"Cantidad de jugadores no valido! \n";
        }
    }
     // --------------------------------------------------
    // CASO 3: JUEGO DE BRISCA
    // --------------------------------------------------
    else if(opc==3){
        if(std::stoi(cantidad)>=2 && std::stoi(cantidad)<=6){
        short contadorR=0;
        short contadorN=0;
        std::string tipo="Brisca";
        tipo+=cantidad;
        short rellenar=0;
        short numeros_escritos[24]; //arreglo donde almacenare los numeros random// 
        bool repetida=false;

        std::ofstream archivo(tipo+".txt");
        if (!archivo.is_open()){
        std::cerr << "No se pudo abrir el archivo " << tipo <<".txt";
        exit(1);
        }
        
        for(int i=0;i<std::stoi(cantidad);i++){
            
            for (int j=0; j<4;j++,rellenar++){ //for para sacar los 4 naipes//
                
                short numero_aleatorio=distribution(generator);
                numeros_escritos[rellenar]=numero_aleatorio;
            
                for (int t=0; t<(rellenar); t++){ //recorre el arreglo con los datos añadidos del numero random//
            
                    if (numeros_escritos[t]==numero_aleatorio){
                        repetida=true;
                        break;
                    }
                }
                if(repetida==false){
                    
                    archivo << numero_aleatorio << " ";
                    if (cartas[numero_aleatorio-1].color == 'R'){
                        contadorR++;
                    }
                    else if (cartas[numero_aleatorio-1].color == 'N'){
                        contadorN++;
                    }
                }
                
                else{
                    repetida=false;
                    j--;
                    rellenar--;
                }    
            }
            
            archivo << std::endl;
        }
        
        archivo.close();
        std::cout << "Cantidad de tarjetas Rojas: " << contadorR <<std::endl;
        std::cout << "Cantidad de tarjetas Negras: " << contadorN <<std::endl;
        }
        else{
            std::cout<<"Cantidad de jugadores no valida! \n";
        }
    }
}


/*****
* Tipo de Función: Función Principal (main)
******
* Resumen Función: Programa principal que solicita al usuario el tipo de juego y la cantidad de jugadores,
* lee el archivo binario "baraja.dat" para obtener la baraja de cartas, 
* crea el archivo de texto correspondiente y reparte las cartas según las reglas del juego elegido.
******
* Input:
* Ninguno (interactivo mediante std::cin).
******
* Returns:
* int, 0 si la ejecución fue exitosa.
*****/
int main(){
    unsigned short int opcion, ncartas;
    
    std::cout << "Ingrese el tipo de juego"<<std::endl;
    std::cout << "1.- Póker (2-7 Jugadores) 2.-Canasta (2-6 Jugadores) 3.-Brisca (2-6 Jugadores)\n";
    std::cin >> opcion;
    std::string cant_jugadores;
    std::cout << "Ingrese la cantidad de jugadores: \n";
    std::cin >> cant_jugadores;
    
    
    std::fstream binario("baraja.dat",std::ios::in|std::ios::binary);
    if (!binario.is_open()){
        std::cerr << "No se pudo abrir el archivo baraja.dat";
        exit(1);
    }
    binario.read((char *)&ncartas,sizeof(unsigned short int));
    Naipe * baraja=new Naipe[ncartas];
    binario.read((char*)baraja,ncartas*sizeof(Naipe));
    binario.close();
   
    Crear_Archivo(cant_jugadores,opcion);
    Repartir_Cartas(cant_jugadores,opcion,baraja,ncartas);


    delete [] baraja;
    return 0;
}