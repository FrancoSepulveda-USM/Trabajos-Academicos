#include "Mundo.h"
#include "Io.h"
#include <stdio.h>
#include <stdlib.h>

void ** mundo;
int uno = 1;
io entrada;
io salida;

/*
Parametro tamanio: int, es el tamaño del mundo
*
Tipo de Retorno: No tiene
*
Crea e inicializa el mundo con el tamaño especificado por el usuario, poniendo en la 
primera casilla del mundo el io de entrada y en la ultima casilla del mundo el io de
salida, las demas casillas las inicializa como vacias donde '\0' se usara para indicar
la casilla vacia.
*/
void crear_mundo(int tamanio){

    entrada.entrada_o_salida = 'E';
    entrada.objeto = &uno;
    salida.entrada_o_salida = 'S';
    salida.objeto = NULL;

    mundo=malloc(tamanio * sizeof(void*));
    
    for (int i=0; i<tamanio;i++){
        
        mundo[i]= malloc(sizeof(casilla));
        
        if (i==0){
            ((casilla*)mundo[i])->tipo_estructura=(entrada.entrada_o_salida);
            ((casilla*)mundo[i])->estructura=&entrada;
        }
        
        else if (i==(tamanio-1)){
            ((casilla*)mundo[i])->tipo_estructura=(salida.entrada_o_salida);
            ((casilla*)mundo[i])->estructura=&salida;
        }  
        
        else{
            ((casilla*)mundo[i])->tipo_estructura='\0';
            ((casilla*)mundo[i])->estructura=NULL;
        }
        
        ((casilla*)mundo[i])->step=NULL;
    }
}

/*
Parametro: No tiene
*
Tipo de Retorno: No tiene
*
Recorre el mundo mostrando casilla por casilla las estrucuturas en cada una, lo que 
resulta en mostrar el mundo completo.
*/
void mostrar_mundo(){
    int i = 0;
    
    printf("----------------\n");
    
    while(((casilla*)mundo[i])->tipo_estructura != 'S'){
        printf("| ");
        printf("%c", ((casilla*)mundo[i])->tipo_estructura);
        printf(" | ");
        i++;
    }
    
    printf("| %c |", ((casilla*)mundo[i])->tipo_estructura);
    printf("\n----------------\n");
}

/*
Parametro: No tiene
*
Tipo de Retorno: No tiene
*
Recorre el mundo casilla por casilla y libera la memoria pedida para cada casilla, 
finalmente libera la memoria del arreglo mundo.
*/
void borrar_mundo(){
    int tamanio=0;

    while(((casilla*)mundo[tamanio])->tipo_estructura != 'S'){
        tamanio++;
    }

    for (int i=0; i < (tamanio+1); i++){
        free(mundo[i]);
    }
    free(mundo);
}

/*
Parametro ticks: int, cantidad de ticks a simular
*
Tipo de Retorno: No tiene
*
Por cada tick se recorre el mundo casilla por casilla, si en la casilla hay una estructura se 
llamara a la funcion step correspondiente a la estructura, si la casilla esta vacia no se hara nada.
*/
void simular(int ticks){
    int j=0, tamanio=0;
    
    while(((casilla*)mundo[tamanio])->tipo_estructura != 'S'){
        tamanio++;
    }

    while(j<ticks){
        printf("Tick: %d\n", j+1);
        
        for (int i =0; i<(tamanio+1) ; i++){
            
            if (((casilla*)mundo[i])->tipo_estructura == 'R' || ((casilla*)mundo[i])->tipo_estructura == 'L' ){
                if(((casilla*)mundo[i])->tipo_estructura == 'R' && ((casilla*)mundo[i+1])->estructura==NULL){
                    ((casilla*)mundo[i])->step(((casilla*)mundo[i])->estructura, i );
                    i++;
                }
                else{
                    ((casilla*)mundo[i])->step(((casilla*)mundo[i])->estructura, i );
                }
            }
            else if(((casilla*)mundo[i])->tipo_estructura == '-' || ((casilla*)mundo[i])->tipo_estructura == '+' || ((casilla*)mundo[i])->tipo_estructura == '*' || ((casilla *)mundo[i])->tipo_estructura == '/'){
                ((casilla*)mundo[i])->step(((casilla*)mundo[i])->estructura, 1);
            }
        }
        j++;
    }
}