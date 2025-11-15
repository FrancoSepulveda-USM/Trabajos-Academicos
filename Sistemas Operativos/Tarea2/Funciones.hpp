#include <iostream>
#include <stdio.h>
#include <vector>
#include <algorithm>
#include <random>
#include <string>
#include <sys/types.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <cstring>
#include <cstdlib> 
#include <sys/wait.h>
#include <semaphore.h>

using namespace std;

#define TAMANIO sizeof(Estado)        //Tamaño usado para posteriormente "pedir" la memoria compartida.                  
#define FILENAME "README.txt"         //Nombre del archivo perteneciente al directorio, usado en la memoria compartida como auxiliar.
const string COLORES[] = {"verde", "rojo", "amarillo","azul"};        //Lista que indexa los nombres de los colores segun los usados en Carta.color (usado para los print).                           
const string ESPECIALES[] = {"cambio sentido", "salto", "roba dos","comodin", "comodin roba cuatro"};  //Listas con los nombres de las cartas especiales se usa a partir de 
                                                                                                       //Carta.numero obteniendo la posicion de la lista con: Indice = (-1*numero)-1
/*
Explicacion cartas especiales: 
    cambio sentido-> numero=-1 |  Salto-> numero=-2 | Roba dos-> numero=-3
    comodin-> numero=-4  y color=-1 | comodin roba 4-> numero=-5  y color=-1 
*/
struct Carta
{
    int color;          //Cartas numericas y especiales con color: Verde-> i=0 | Rojo-> i=1 | Amarillo-> i=2 | Azul-> i=3. Especiales sin color:  comodin-> color=-1 | comodin roba 4-> color=-1
    int numero;         //Se usa de forma directa para numericas y especiales con color. Se usa para identificar que tipo de carta especial es en caso de serlo.
    bool tipo;          //tipo==TRUE:Carta especial. tipo==FALSE:Carta numerica.
};

struct Estado {
    Carta mazo [79];    //Mazo completo, donde se sacan cartas
    Carta pila;         //Muestra la carta superior de lapila de descarte(solo importa la superior)
    bool estado;        //Determina si el juego sigue valido
    pid_t jugador [4];  //Se van a guardar los pids de proceso de cada jugador (indexada por jugador)
    int cabeza;         //Posicion de la cola del mazo, ira disminuyendo
    int jugador_activo; //Indice del jugador que le toca jugar
    bool direccion;     //true->de izq a der | false->de der a izq
};


/*
**
*Entrada: a (entero) ->Limite inferior del tramo 
*         b (entero) ->Limite superior del tramo
**
*Explicacion: A traves del uso de la libreria random se obtiene un numero entero aleatorio entre a y b.
*Se usa a la hora de hacer jugar a los distintos BOTS.
**
*Salida: aux (entero)
**
*/
int numero_aleatorio(int a, int b){
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> distrib(a,b);
    return distrib(gen);
}


/*
**
*Entrada: estado (Estado) ->Variable que contiene los datos comunes del juego (en la memoria compartida)
          mazo(vector<Carta>) ->Mazo personal del jugador que la llame
**
*Explicacion: Recibe el estado (variable de la memoria compartida) y el mazo particular del jugador que va 
*a hacer el turno. Se usa para verificar el turno del jugador antes de efectuarlo. Viendo en la pila de descarte
*se evalua si se salta o no el turno, a su vez si tiene o no que robar cartas. Se aislan los casos de roba 2 y 4,
*revisando asi las flags mencionadas en el struct de Carta. En caso de que sea alguna de estas cartas dentro de esta
*funcion se implementan los robos de cartas y tambien evita que el presente jugador pueda jugar (retorna true). 
*En caso de no encontrar dichos casos procede con la ejecucion del turno en el tablero (retorna false).
**
*Salida: aux (bool)
**
*/
bool revisar_turno(Estado * estado, vector<Carta> & mazo){
    if(estado->pila.numero==-5){          //Ver si hay roba 4 
        cout<<"\n******** Se salto el turno del jugador "<<estado->jugador_activo<<" y roba 4 cartas********"<<endl;  //Muestra quien se salto el turno
        for(int i =0;i<4;i++){
            mazo.push_back(estado->mazo[estado->cabeza]);
            estado->cabeza-=1;
        }
        estado->pila.numero = -6;
        return true;
    }else{ 
        if(estado->pila.numero==-3){       //Ver si hay roba 2 
            cout<<"\n******** Se salto el turno del jugador "<<estado->jugador_activo<<" y roba 2 cartas********"<<endl;  //Muestra quien se salto el turno
            for(int i =0;i<2;i++){
                mazo.push_back(estado->mazo[estado->cabeza]);
                estado->cabeza-=1;
            }
            estado->pila.numero = -6;
            return true;          
        }
    }
    return false;
}


/*
**
*Entrada: mazo(vector<Carta>) ->Mazo personal del jugador que la llame
**
*Explicacion: Recibe el mazo una vez inicializado (vacio) y va agregando, en orden las cartas segun los requerimientos 
*hechos en el enunciado. una vez terminada la ejecucion, al haberse pasado por referencia, dentro de la variable mazo
*se encontraran todas las cartas en orden. Mencionar que siempre tendran el mismo orden por lo que posteriormente en el
*Main() se desordenara con el metodo shuffle.
*
*
**
*Salida: No tiene
**
*/
void crear_mazo(vector<Carta> & mazo){
    for(int i=0;i<4;i++){
        for(int w =0; w<2;w++){
            for(int j =1;j<=9;j++){    //Cartas numericas del 1 al 9
                Carta aux; 
                aux.color = i;
                aux.numero = j;
                aux.tipo = 0;
                mazo.push_back(aux);
            }
            Carta aux; 
            aux.color = i;             //Cambios de sentido
            aux.numero = -1;
            aux.tipo = 1;
            mazo.push_back(aux);   
            aux.color = i;             //Salto
            aux.numero = -2;
            aux.tipo = 1;
            mazo.push_back(aux);     
            aux.color = i;             //Comodin roba 2
            aux.numero = -3;
            aux.tipo = 1;
            mazo.push_back(aux);                              
        }
        Carta aux;
        aux.color =i;                  //0s
        aux.numero = 0;
        aux.tipo = 0;
        mazo.push_back(aux);
        aux.color =-1;                 //Comodin
        aux.numero = -4;
        aux.tipo = 1;
        mazo.push_back(aux);
        aux.color =-1;                 //Comodin roba 4
        aux.numero = -5;
        aux.tipo = 1;
        mazo.push_back(aux);

    }
    return;
}


/*
**
*Entrada: carta(Carta) ->Carta que se desea mostrar
**
*Explicacion: Funcion utilizada para mostrar por consola la carta de la pila de descarte. Se implemento con el fin de 
*facilitar el testeo. Recibe como parametro la carta "superior" de la pila de descarte. una vez mostrada en dicho formato
*se termina la ejecucion.
**
*Salida: No tiene
**
*/
void ver_carta(Carta carta){
        string especial,tipo,color;
        if(carta.tipo){          //especial
            tipo = "Especial";
            if(carta.numero ==-6){
                especial = "roba 2/4";
            }else{
                especial = ESPECIALES[(-1*carta.numero)-1];
            }
            
            if(carta.color ==-1){
                color = "No tiene";
            }else{
                color = COLORES[carta.color];
            }
            cout<<"       Tipo-> "<<tipo<< " | Color-> "<<color<<" | categoria-> "<<especial<<endl;
        }else{
            tipo = "Numerica";
            color = COLORES[carta.color];
            cout<<"       Tipo-> "<<tipo<< " | Color-> "<<color<<" | Numero-> "<<carta.numero<<endl;
        }
}


/*
**
*Entrada: mazo(vector<Carta>) ->Mazo personal del jugador que la llame
**
*Explicacion: Recibe un mazo de cartas e itera sobre el mostrando todas sus cartas en un formato agradable para el testeo (en
*palabras). Contiene una logica similar a "ver_carta(Carta carta)" pero debido a ciertas diferencias en el manejo de roba 2 y 4 se
*opto por separar. Esta funcion se usa para ver por consola el mazo particular de cada uno de los jugadores, facilitando la interaccion.
*Para la transformacion a lenguaje natural se usaron las listas: "ESPECIALES" y "COLORES".
**
*Salida: No tiene
**
*/ 
void ver_mazo(vector<Carta> & mazo){
    cout<<"\nLAS CARTAS DEL JUGADOR SON:"<<endl;
    for(int i = 0; i<mazo.size();i++){
        string color, tipo;
        if(mazo[i].tipo){              //especial
            string especial;
            tipo = "Especial";
            especial = ESPECIALES[(-1*mazo[i].numero)-1];
            if(mazo[i].color ==-1){
                color = "No tiene";
            }else{
                color = COLORES[mazo[i].color];
            }
            cout<<"       ["<<i<<"]  Tipo-> "<<tipo<< " | Color-> "<<color<<" | categoria-> "<<especial<<endl;
        }else{
            tipo = "Numerica";
            color = COLORES[mazo[i].color];
            cout<<"       ["<<i<<"]  Tipo-> "<<tipo<< " | Color-> "<<color<<" | Numero-> "<<mazo[i].numero<<endl;
        }
        
    }
    return;
}


/*
**
*Entrada: mazo(vector<Carta>) ->Mazo personal del jugador que la llame
          pila(Carta) ->Carta de la pila (va a ser parte de la memoria compartida medinte Estado)
**
*Explicacion: Verifica que si para determinado mazo y carta en la pila de descarte, existan cartas del mazo habilitadas para poder jugar.
*Sirve para ver, en base a la logica para jugar la carta, si el mazo tiene o no posibilidades de jugar para dicha carta en la pila de descarte.
*En caso de poder jugar alguna carta del mazo la funcion retorna true, de lo contrario false. Mencionar que en la practica se usa con el mazo
*del jugador antes de jugar, para en caso de no poder obligarlo a tomar carta
**
*Salida: aux (bool)
**
*/
bool verificar(vector<Carta> & mazo,Carta pila){
    for(int i =0;i<mazo.size();i++){
        if(mazo[i].color == pila.color || mazo[i].numero == pila.numero || mazo[i].color == -1){
            return true;
        }
    }
    return false;
}


/*
**
*Entrada: estado (Estado) ->Variable que contiene los datos comunes del juego (en la memoria compartida)
          mazo (vector<Carta>) ->Mazo personal del jugador que la llame
          indice (int) ->indice de la carta del mazo que se desea operar
          rol (int) ->flag para ver si es usuario o bot. rol=0:BOT ; si no USUARIO
**
*Explicacion: Recibe esos parametros con el fin de realizar los efectos en el tablero comun(estado) de acuerdo
*a las cartas especiales. Esta funcion es la encargada de operar solo ese tipo de Cartas con el fin de modularizar.
*Mencionar que en los puntos que se requeria de una interaccion por parte del usuario para tomar la decision, por ejemplo
*roba 4, se empleo la funcion "numero_aleatorio(int a, int b)" para obtener dicha decision de forma aleatoria. En este punto
*se empleo el valor de Carta.numero para identificar cada tipo de carta especial. Debido a los efectos de las cartas "Roba 2"
*y "Roba 4" su implmentacion se dejo a medias, terminandola (como ya se menciono) en "revisar_turno(Estado * estado, vector<Carta> & mazo)",
*como se puede evidenciar en el codigo se dejan flags en esas cartas para manejarlas posteriormente.
**
*Salida: No tiene
**
*/
void hacer_jugada_aux( Estado * estado,vector<Carta> & mazo,int indice, int rol){ //Solo cartas especiales
    int color_carta = mazo[indice].color;
    if(color_carta <0){                              //Si da lo mismo el color solo pueden ser "Comodin o Roba 4"
        if(mazo[indice].numero ==-4){                //Comodin
            int opcion=-1;
            if(rol==0){                              //Bot
                opcion = numero_aleatorio(0,3);
                cout<<"Escogio opcion "<<opcion<<endl;
            }
            else{
                while(!(opcion==0 || opcion==1 || opcion==2 || opcion==3)){
                    cout<<"Seleccione dentro de los siguientes colores (Asuma que estan indexados del 0)"<<endl;
                    cout<<"verde, rojo, amarillo,azul"<<endl;
                    cin>>opcion;                  
                }
            }
            estado->pila = mazo[indice];
            estado->pila.color = opcion;
            estado->pila.tipo = false;
            mazo.erase(mazo.begin() + indice);
            
        }else{                                       //Roba cuatro
            int opcion=-1;
            if(rol==0){                              //Bot
                opcion = numero_aleatorio(0,3);
                cout<<"Escogio opcion "<<opcion<<endl;
            }
            else{
                while(!(opcion==0 || opcion==1 || opcion==2 || opcion==3)){
                    cout<<"Seleccione dentro de los siguientes colores (Asuma que estan indexados del 0)"<<endl;
                    cout<<"verde, rojo, amarillo,azul"<<endl;
                    cin>>opcion;                  
                }
            }
            estado->pila = mazo[indice];
            estado->pila.color = opcion;
            mazo.erase(mazo.begin() + indice);            
        }
    }else{                                           //Cartas especiales con color. Son el "Cambio de sentido", "Salto" y "Roba dos" 
        if(mazo[indice].numero == -1){               //Cambio de sentido
            estado->pila = mazo[indice];
            estado->direccion = !(estado->direccion);
            cout<<"********** CAMBIO DE SENTIDO **********\n";
            mazo.erase(mazo.begin() + indice);
        }else{
            if(mazo[indice].numero == -2){           //Salto
                estado->pila = mazo[indice];
                if(estado->direccion){
                    estado->jugador_activo += 1;  
                }else{
                    estado->jugador_activo -= 1;
                }

               
                if(estado->jugador_activo >3){       //Imprimir el salto
                    cout<<"******** Se salto el turno del jugador "<<estado->jugador_activo-4<<" ********"<<endl;
                }
                else if (estado->jugador_activo<0)
                {
                    cout<<"******** Se salto el turno del jugador "<<estado->jugador_activo+4<<" ********"<<endl;
                }
                else{
                    cout<<"******** Se salto el turno del jugador "<<estado->jugador_activo<<" ********"<<endl;
                }
                mazo.erase(mazo.begin() + indice);
            }else{                                  //Roba dos               
                estado->pila = mazo[indice];
                mazo.erase(mazo.begin() + indice);

            }
        }
    }
    return;
}


/*
**
*Entrada: estado (Estado) ->Variable que contiene los datos comunes del juego (en la memoria compartida)
          mazo (vector<Carta>) ->Mazo personal del jugador que la llame
          indice (int) ->indice de la carta del mazo que se desea operar
          rol (int) ->flag para ver si es usuario o bot. rol=0:BOT ; si no USUARIO
**
*Explicacion: Recibe la jugada que se desea hacer(indice del mazo) y ve si es una jugada valida segun las normas. Si es una operacion
*valida, pasa la carta a la pila en caso de ser numerica o la juega mediante "hacer_jugada_aux(estado,mazo,indice,rol)" si es especial.
*Si la jugada es valida se realiza y retorna true, de lo contrario false.
**
*Salida: aux (bool)
**
*/
bool hacer_jugada( Estado * estado,vector<Carta> & mazo,int indice,int rol){
    if(mazo[indice].color == estado->pila.color || mazo[indice].numero == estado->pila.numero || (mazo[indice].tipo && mazo[indice].color==-1)){
        if(!(mazo[indice].tipo && mazo[indice].color==-1)){
            if(mazo[indice].tipo){                        //Carta especial CON color
                hacer_jugada_aux(estado,mazo,indice,rol); //Jugador
            }else{                                        //Carta numerica
                Carta aux = mazo[indice];
                mazo.erase(mazo.begin() + indice);
                estado->pila = aux; 
            }
        }else{                                        //Carta especial SIN color
            hacer_jugada_aux(estado,mazo,indice,rol); //Jugador
        }
        return true;
    }else{
        return false;
    }
}


/*
**
*Entrada: estado (Estado) ->Variable que contiene los datos comunes del juego (en la memoria compartida)
          mazo (vector<Carta>) ->Mazo personal del jugador que la llame
          num_turno (int) ->Flag para saber si se llamo de forma recursiva a la funcion o no.
          rol (bool) ->flag para ver si es usuario o bot. rol=0:BOT ; si no USUARIO
**
*Explicacion: Hace de intermediario entre el flujo del juego: "tablero(Estado * estado, vector<Carta> & mazo)" y 
*"hacer_jugada( Estado * estado,vector<Carta> & mazo,int indice,int rol)". En esta funcion se maneja el flujo de la interaccion entre el
*usuario y el programa, analizando inputs (llamandose recursivamente en caso de ser incorrectos) y re dirigiendo donde corresponda.
*En cuanto a la interaccion con el mazo aca solamente se maneja el sacar cartas del fondo comun(accediendo a la memoria compartida a traves de estado).
**
*Salida: No tiene
**
*/
void jugar(bool rol, Estado * estado,vector<Carta> & mazo, int num_turno){
    bool puede = verificar(mazo, estado->pila);   //Evalua si tiene alguna carta en su mazo que se pueda jugar segun esa pila
    cout<<"\nPILA: "<<endl;
    ver_carta(estado->pila);
    if(rol){                     //TURNO JUGADOR
        ver_mazo(mazo);
        int opcion;
        if(puede){               //Si puede --> Juega
            
            if(num_turno>0){     //Una vez saca la carta se vuelve a iterar y entra aca
                int x;
                cout<<"Quieres intentar jugar la carta? (SI->1 | NO->Cualquier otro caso) "<<endl;
                cin>>x;
                if(x != 1){
                    return;
                }
            }            
            cout<<"\nCual de sus "<< mazo.size()<<" cartas desea usar(SUPONGA QUE ESTAN INDEXADAS DESDE EL 0)\n";
            cin>> opcion;
            if(opcion < 0 || opcion >=mazo.size() ){                   //Manejo de inputs
                cout<<"Numero fuera de rango"<<endl;
                jugar(rol,estado,mazo,0);
            }else{
                bool resultado = hacer_jugada(estado,mazo,opcion,1);    //Rol=1 jugador. Se evalua y hace (si corresponde) la jugada con la carta de indice opcion
                if(!resultado){                                         //Revisa si puede jugar el jugador o no.
                    jugar(rol,estado,mazo,0);                           //Cuando escoge una carta que no se puede jugar, se vuelve a llamar.
                }else{
                    return;
                } 

            }            
        }else{                   //Si no puede --> Saca carta
            if(num_turno>0){     //Si es segunda vez consecutiva que se llama se sale de la funcion ya que no puede seguir sacando cartas
                cout<<"********** No se pueden seguir sacando cartas, se omite el turno (NO HAY CARTAS PARA JUGAR)**********"<<endl;
                return;
            }
            cout<<"Se va a sacar una carta de la mesa"<<endl;
            mazo.push_back(estado->mazo[estado->cabeza]);
            estado->cabeza -=1;
            jugar(true,estado,mazo,num_turno+1);
        }

    }
    else{                   //TURNO BOT
        cout<<"Jugando el bot numero "<<estado->jugador_activo<<" Su mazo es el siguiente: "<<endl;
        ver_mazo(mazo);
        if(puede){                                  //Si puede --> Juega
            for(int i =0; i<mazo.size(); i++){      //El bot elije la carta a jugar segun indice(la primera apta que encuentre)
                Carta pila = estado->pila;
                if(mazo[i].color == pila.color || mazo[i].numero == pila.numero || mazo[i].color == -1){
                    hacer_jugada(estado,mazo,i,0);  //Rol=0->bot. Se evalua y hace (si corresponde) la jugada con la carta de indice opcion
                    return;
                } 
            }            
        }else{                                      //Si no puede --> Saca carta
            if(num_turno>0){                        //Si es segunda vez consecutiva que se llama se sale de la funcion ya que no puede seguir sacando cartas
                cout<<"********** No se pueden seguir sacando cartas, se omite el turno (NO HAY CARTAS PARA JUGAR)**********"<<endl;
                return;
            }
            cout<<"Se va a sacar una carta de la mesa"<<endl;
            mazo.push_back(estado->mazo[estado->cabeza]);
            estado->cabeza -=1;
            jugar(false,estado,mazo,num_turno+1);            
        }
    }
    return;
}


/*
**
*Entrada: estado (Estado) ->Variable que contiene los datos comunes del juego (en la memoria compartida)
          mazo (vector<Carta>) ->Mazo personal del jugador que la llame
**
*Explicacion: Esta funcion es la llamada desde el programa principal "Main.cpp", el cual se encarga de filtrar los procesos, debido a esto a tablero
*llega la informacion de cada proceso/jugador en particular. De forma general se encarga de revisar el turno(ver si hay comodin) y proceder con la funcion
*dedicada a jugar si corresponde. Se empleo esta funcion para implementar la interfaz con la que tendra que interactuar el usuario a la hora de jugar, a su vez
*en ese punto de la ejecucion se determina el ganador, luego de jugar se evalua si gano o no el jugador que esta ejecutando en ese momento.
**
*Salida: aux (int)
**
*/
int tablero(Estado * estado, vector<Carta> & mazo){
    int index = estado->jugador_activo; 
    pid_t pid_jugador = estado->jugador[index];
    if(pid_jugador == getpid()){               //Se uso para verificar el flujo
        if(index == 0){
            if(revisar_turno(estado,mazo)){    //Si revisar encuentra los comodin rabo 2 o 4 se salta el turno y omite jugar
                return 1;
            }
            cout<<"字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字\n";
            cout<<"\n   웃   ESTA JUGANDO EL USUARIO (jugador "<<estado->jugador_activo<<")    웃   "<<endl;
            jugar(true, estado,mazo,0);        //Jugar en modo Usuario   
            cout<<"字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字字\n";
            if(mazo.size()==0){                //Si se acaba el mazo particular de ese jugador se da por ganador
                cout<<"GANO EL JUGADOR: "<<estado->jugador_activo<<endl;
                estado->estado=false;
            }
            
        }else{
            if(revisar_turno(estado,mazo)){    //Si revisar encuentra los comodin rabo 2 o 4 se salta el turno y omite jugar
                return 1;
            }
            cout<<"\n (◕‿◕) ESTA JUGANDO BOT "<<estado->jugador_activo<<" (◕‿◕) "<<endl;
            jugar(false, estado,mazo,0);       //Jugar en modo bot
            if(mazo.size()==0){                //Si se acaba el mazo particular de ese jugador se da por ganador
                cout<<"GANO EL JUGADOR: "<<estado->jugador_activo<<endl;
                estado->estado=false;
            }
        }
    }
    return -1;
}
