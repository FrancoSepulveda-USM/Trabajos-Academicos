#include "Io.h"
#include "Manufactura.h"
#include "Robot.h"
#include "Mundo.h"
#include <stdio.h>
#include <stdlib.h>
int tamanio;

/*
Parametro: No tiene
*
Tipo de Retorno: No tiene
*
Construye e inicializa las estructuras robot y manufactura en la posicion indicada
siempre y cuando esta sea valida, en caso de no ser valida la posicion, se imprime un mensaje 
correspondiente y se usa 'return' para salir de la funcion
*/
void construir()
{   
    int pos, opc, dir;
    
    printf("Ingrese posicion: ");
    scanf("%d", &pos);
    
    if(pos<=1 || pos>=tamanio){
        printf("Posicion no valida\n");
        return;
    }
    
    if(((casilla *) mundo[pos-1])->tipo_estructura != '\0'){    
        printf("Primero debe destruir la estructura en dicha posicion!\n");
        return;
    }
    
    printf("Elige una opcion para construir\n");
    printf("1.- Robot\n2.- Manufactura\n");
    scanf("%d", &opc);
    
    if(opc==1){
    
        printf("Direccion inicial\n");
        printf("0.- Izquierda\n1.- Derecha\n");
        scanf("%d",&dir);
    
        if(dir!=0 && dir!=1){
            printf("Direccion invalida\n");
            return;
        }
    
        robot * R=(robot*)malloc(sizeof(robot));
        R->inventario = (int *)malloc(sizeof(int));
        R->tiene_inventario='V';
        ((casilla *) mundo[pos-1])->estructura = R;
        ((casilla *) mundo[pos-1])->step = step_robot;
    
        if(dir==0){
            R->direccion = 0;
            ((casilla *) mundo[pos-1])->tipo_estructura = 'L';
        }
    
        else{
            R->direccion = 1;
            ((casilla *) mundo[pos-1])->tipo_estructura = 'R';
        }  
    }
    
    else if (opc==2){
        int ope;
        
        printf("Elige una operacion\n");
        printf("1.- Sumar\n2.- Restar\n3.- Multiplicar \n4.- Dividir\n");
        scanf("%d",&ope);
        
        if(ope>4 || ope<1){
            printf("Operacion invalida\n");
            return;
        }
        
        manufactura * Manu = (manufactura*)malloc(sizeof(manufactura));
        
        for (int j=0; j<10; j++){
            Manu->inventario[j]=(int *)malloc(sizeof(int));
            Manu->salida[j]=(int *)malloc(sizeof(int));
        }
        
        Manu->tamanio=0;
        Manu->tamanio_salida=0;
        
        switch (ope){
        case 1:
            Manu->operar=operar_suma;
            ((casilla *) mundo[pos-1])->tipo_estructura = '+';
            break;
        case 2:
            Manu->operar=operar_resta;
            ((casilla *) mundo[pos-1])->tipo_estructura = '-';
            break;
        case 3:
            Manu->operar=operar_multiplicacion;
            ((casilla *) mundo[pos-1])->tipo_estructura = '*';
            break;
        case 4:
            Manu->operar=operar_division;
            ((casilla *) mundo[pos-1])->tipo_estructura = '/';
            break;
        default:
            break;
        }
        
        ((casilla *) mundo[pos-1])->estructura = Manu;
        ((casilla *) mundo[pos-1])->step = step_craft;
    }
    
}
/*
Parametro: No tiene
*
Tipo de Retorno: No tiene
*
Destruye la estructura en la posicion indicada y reiniciliza los datos de la 
casilla a su forma default, en caso de que la posicion en el mundo sea una Io, este vacia 
o no sea valida, se imprime un mensaje por pantalla y se sale de la funcion.
*/
void destruir()
{
    int posi;
    
    printf("Ingrese coordenada: \n");
    scanf("%d",&posi);
    
    if((posi==1) || posi==tamanio){
        printf("No se pueden destruir las IO's\n");
        return;
    }
    
    else if((posi<1) || posi>tamanio){
        printf("Posicion invalida\n");
        return;
    }

    if(((casilla *) mundo[posi-1])->tipo_estructura == 'R' || ((casilla *) mundo[posi-1])->tipo_estructura == 'L'){    
        robot * R = (robot *)((casilla *) mundo[posi-1])->estructura;
        free(R->inventario);
    
        ((casilla *) mundo[posi-1])->tipo_estructura = '\0';
        ((casilla *) mundo[posi-1])->step=NULL;
        free(((casilla *) mundo[posi-1])->estructura);
        ((casilla*)mundo[posi-1])->estructura=NULL;
    }
    
    else if (((casilla *) mundo[posi-1])->tipo_estructura == '+' || ((casilla *) mundo[posi-1])->tipo_estructura == '-' || ((casilla *) mundo[posi-1])->tipo_estructura == '*' || ((casilla *) mundo[posi-1])->tipo_estructura == '/'){
        
        manufactura * Manu = ((manufactura *)((casilla *) mundo[posi-1])->estructura);
        ((casilla *) mundo[posi-1])->tipo_estructura = '\0';
        ((casilla *) mundo[posi-1])->step=NULL;
        
        for (int j = 0; j < 10; j++){
            free(Manu->inventario[j]);       
            free(Manu->salida[j]);   
        }
        
        free(Manu);
        ((casilla*)mundo[posi-1])->estructura=NULL;
    }
    
    else{
        printf("No hay estructura en la posicion indicada\n");
    }
}

/*
Parametro: No tiene
*
Tipo de Retorno: No tiene
*
Da la informacion de la estructura que este en la posicion indicada, en caso de no haber
estructura, se manda un mensaje por pantalla indicando que esta vacia y si la posicion 
no es valida tambien manda un mensaje por pantalla y se hace un retorno de la funcion. 
*/
void informacion()
{
    int posi;
    printf("VER INFORMACION EXTRA\n");
    printf("Ingrese coordenada: \n");
    scanf("%d",&posi);
    
    if((posi<1) || posi>tamanio){
        printf("Posicion invalida\n");
        return;
    }
    
    if(posi==1 || posi==tamanio){
        printf("IO >>\n");
        printf("%s\n", (posi==1) ? "Tipo: Entrada":"Tipo: Salida");
    }
    
    else if(((casilla *) mundo[posi-1])->tipo_estructura == 'R' || ((casilla *) mundo[posi-1])->tipo_estructura == 'L'){
        robot * R = ((robot *)((casilla *) mundo[posi-1])->estructura);
        printf("Robot >>\n");
        printf("Direccion actual: %s\n", (R->direccion==1) ? "Derecha":"Izquierda");
    
        if(R->tiene_inventario=='V'){
            printf("Inventario: VACIO\n");
        }
    
        else{
            printf("Inventario: %d\n", *(R->inventario));
        }
    }
    
    else if (((casilla *) mundo[posi-1])->tipo_estructura == '+' || ((casilla *) mundo[posi-1])->tipo_estructura == '-' || ((casilla *) mundo[posi-1])->tipo_estructura == '*' || ((casilla *) mundo[posi-1])->tipo_estructura == '/'){
        manufactura * Manu = ((manufactura *)((casilla *) mundo[posi-1])->estructura);
        printf("Manufactura >>\n");
        printf("Operacion %c\n", ((casilla *) mundo[posi-1])->tipo_estructura);
        printf("Inventario: ");
    
        for (int j = 0; j < Manu->tamanio; j++){
            printf("| %d |",*(Manu->inventario[j]));
        }
    
        printf("\nSalida: ");
    
        for (int j = 0; j < Manu->tamanio_salida; j++){
            printf("| %d |",*(Manu->salida[j]));
        }
    
        printf("\n");
    }
    
    else if(((casilla *) mundo[posi-1])->tipo_estructura == '\0'){
        printf("Casilla vacia\n");
    }
}

/*
Parametro: No tiene
*
Tipo de Retorno: No tiene
*
Recorre el mundo para liberar la memoria de las estructuras robot y manufactura presentes
en el, tambien llama a la funcion borrar_mundo implementada en Mundo.c
*/
void salir()
{   
    for(int i = 0; i<tamanio; i++){
        
        if(((casilla *) mundo[i])->tipo_estructura == 'L' || ((casilla *) mundo[i])->tipo_estructura == 'R'){
            robot * R = (robot *)((casilla *) mundo[i])->estructura;
            free(R->inventario);
            free(((casilla *) mundo[i])->estructura);
        }
        
        else if(((casilla *) mundo[i])->tipo_estructura == '+' || ((casilla *) mundo[i])->tipo_estructura == '-' || ((casilla *) mundo[i])->tipo_estructura == '*' || ((casilla *) mundo[i])->tipo_estructura == '/'){
            manufactura * Manu = ((manufactura *)((casilla *) mundo[i])->estructura);
        
            for (int j = 0; j < 10; j++){
                free(Manu->inventario[j]);
           
                free(Manu->salida[j]);   
            }
        
            free(Manu);
        }
    }
    borrar_mundo(); 
}

/*
Parametro: No tiene
*
Tipo de Retorno: int
*
Maneja la interfaz del usuario pidiendo el tamaño del mundo, mostrando el mundo, pidiendo las opciones 
del juego y gestionando cada opcion escogida por el usuario.
*/
int main()
{
    
    printf("Factory of Numbers\n");
    printf("Ingrese largo ");
    scanf("%d", &tamanio);
    crear_mundo(tamanio); 
    mostrar_mundo(); 
    
    int opcion;
    
    while(1){
        
        printf("\n 1.- Construir 2.-Destruir\n");
        printf("3.- Simular 4.-Informacion extra 5.-Salir\n");
        printf("Ingrese una accion: ");
        scanf("%d", &opcion);

        if (opcion==1){
            construir();
        }
        
        else if (opcion==2){
            destruir();
        }
        
        else if (opcion==3){
            int ticks;
            printf("Ingrese cantidad de ticks: \n");
            scanf("%d",&ticks);
            
            if(ticks<0){
                printf("Cantidad invalida\n");
            }
            
            else{
                simular(ticks);
            }
            
        }
        
        else if (opcion==4){
            informacion();
        }
        
        else if (opcion==5){
            salir();
            break;
        }
        
        else{
            printf("Opcion invalida\n");
        }

        mostrar_mundo();
    }
    
    return 0;
}