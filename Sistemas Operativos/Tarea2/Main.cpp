#include "Funciones.hpp"

int main(){
    vector<Carta> mazo; 
    sem_t semaforo, semaforo2; 

    sem_init(&semaforo, 1,1);
    sem_init(&semaforo2, 1,1);
    crear_mazo(mazo);

    std::random_device rd; 
    std::mt19937 g(rd());   
    std::shuffle(mazo.begin(),mazo.end(),g);     // Mezcla el mazo de forma aleatoria
    
    Estado estado; 
    int j = 0;
    while(j>=0){          //Iniciar pila de descarte(Se busca una Carta numerica)
        if(mazo[j].tipo==false){
            estado.pila.color = mazo[j].color;
            estado.pila.numero = mazo[j].numero;
            estado.pila.tipo = mazo[j].tipo;
            mazo.erase(mazo.begin()+j);
            break;   
        }
        j++;
    }
    
    
    int tamanio = mazo.size() - 28;   //Se inicializa el estado localmente
    estado.cabeza= tamanio -1;
    estado.estado = 1;
    estado.direccion =true;           //Se inicia en sentido de izquierda a derecha
    for(int i =0 ; i<4; i++){
        estado.jugador[i] = 0;
    }
    for(int i = 0; i<tamanio; i++){
        estado.mazo[i] = mazo[i+28];
    }
    
    key_t llave = ftok(FILENAME,65);   //Iniciar memoria compartida.
    int shmid = shmget(llave, sizeof(Estado), 0666|IPC_CREAT);
    Estado * estado_shm = (Estado *)shmat(shmid, NULL,0);
    estado_shm->cabeza = estado.cabeza;       //Se pasan los valores del estado a la memoria compartida(estado_shm)
    estado_shm->estado = estado.estado;
    estado_shm->jugador_activo = 0; 
    estado_shm->pila = estado.pila;
    estado_shm->direccion = estado.direccion; //DIRECCION
    for(int i =0 ; i<4; i++){
        estado_shm->jugador[i] = estado.jugador[i];
    }
    for(int i = 0; i<tamanio; i++){
        estado_shm->mazo[i]=estado.mazo[i];
    }

    pid_t pid_padre = getpid();
    vector<Carta> mazo_personal;
    for(int i =0;i<4;i++){      //Se arma la jerarquia: 1 padre y 4 hijos del mismo proceso padre.
        pid_t pid; 
        pid = fork();        
        if (pid !=0){
            continue;
        }else{
            for(int j = i*7 ;j<(i+1)*7;j++){        //Se inician los mazos de cada jugador
                mazo_personal.push_back(mazo[j]);
            }
            key_t llave = ftok(FILENAME,65);
            int shmid = shmget(llave, sizeof(Estado), 0666);
            Estado * estado_shm = (Estado *)shmat(shmid, NULL,0);
            estado_shm->jugador[i] = getpid();      //Se guardan los pids de cada jugador en la memoria compartida
            shmdt(estado_shm);
            break;
        }   
    }

    while(estado_shm->estado){                      //Se maneja con este ciclo la secuencia del juego
        if(estado_shm->cabeza<0){                   //En caso de que se acaben las cartas del mazo comun
            estado_shm ->mazo[0].color = 1000;      //Se va a usar para ver cual gana
            break;
        }
        if(estado_shm->jugador[estado_shm->jugador_activo] == getpid()){   //Bloque para jugar. Solo juega el que le toca, se controla con los pids
            sem_wait(&semaforo);                    //Se marca como ocupado el semaforo para que los otros procesos esperen
            tablero(estado_shm,mazo_personal);      //Se juega con dicho jugador
            if(estado_shm->direccion){              //Cambio de indicador para el jugador que le toca la proxima iteracion. Caso de izq a der
                estado_shm->jugador_activo +=1;
                if(estado_shm->jugador_activo >3){
                    estado_shm->jugador_activo = (estado_shm->jugador_activo - 4);
                }    
            }else{                                  //Cambio de indicador para el jugador que le toca la proxima iteracion. Caso de der a izq
                estado_shm->jugador_activo -=1;
                if(estado_shm->jugador_activo <0){
                    estado_shm->jugador_activo = (estado_shm->jugador_activo + 4);
                }                   
            } 
            sem_post(&semaforo);                    //Se libera el semaforo
        }else{
            sleep(1/2);             //Se agrega este para que use el semaforo si o si el proceso que le toca
            sem_wait(&semaforo);    //Espera a que termine el proceso que esta jugando
            sleep(3.5);             //Para que muestre con mas tiempo las jugadas 
            sem_post(&semaforo);

        }
    }


    sem_wait(&semaforo2);
    for(int i = 0;i<4;i++){         //Se va a ir mostrando la informacion final de cada uno de los jugadores
        if(estado_shm->jugador[i] == getpid()){
            if(estado_shm->cabeza<0){
                if(mazo_personal.size()<estado_shm->mazo[0].color){     //En caso de que se acaben las cartas del mazo comun
                    estado_shm->mazo[0].color = mazo_personal.size();
                    estado_shm->jugador_activo = i;                     //Guarda el jugador que gano. Gana el con menos cartas en su mazo hasta ese momento
                }
            }
            cout<<"Cantidad de cartas del jugador "<<i<<": "<<mazo_personal.size()<<endl;
            ver_mazo(mazo_personal);              
            break;
        }    
    }
    sem_post(&semaforo2);

    if(pid_padre == getpid()){          //El padre es el ultimo en cortarse y muestra el resultado
        for (int i = 0; i < 4; ++i) {   // Esperar a que todos los hijos terminen
            wait(nullptr);  
        }
        if(estado_shm->cabeza<0){       //En caso de que se acaben las cartas del mazo comun
            cout<<"Por falta de cartas en el mazo, se acabo el juego. Gano el jugador "<<estado_shm->jugador_activo<<" Con la cantidad de cartas "<<estado_shm->mazo[0].color<<endl;
        }else{                          //En caso de que termine de forma normal
            cout<<"Cantidad de cartas restantes en el mazo: "<<estado_shm->cabeza + 1<<endl;
        }
        for(int i =0; i<4;i++){         //Se muestra con fines de testeo, no tiene implicancia en el desempeño
            cout<<"Pid-DEL-HIJO: "<<i<<" ->"<<estado_shm->jugador[i]<<endl;
        }
        sem_destroy(&semaforo);         //Se liberan ambos semaforos
        sem_destroy(&semaforo2);
        shmdt(estado_shm);              //Se libera la memoria compartida
        shmctl(shmid,IPC_RMID,NULL);
    }
    return 0;
}