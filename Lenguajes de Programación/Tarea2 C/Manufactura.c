#include "Manufactura.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

/*
Parametro estructura : void *, es la direccion de la manufactura
Parametro x : int, x siempre sera 1 para que sea solo 1 tick
*
Tipo de Retorno: No tiene
*
Se encarga de simular 1 tick de la manufactura llamando a la funcion operar correspondiente
a la Manufcatura pasada por parametro
*/
void step_craft(void *estructura, int x){
    
    manufactura * manu = (manufactura *)estructura;

    for(int i=0; i<x; i++){
        
        if((manu->tamanio)>=2 && (manu->tamanio_salida)<10){
            
            int * resul = manu->operar(manu->inventario[manu->tamanio-1], manu->inventario[manu->tamanio-2]);

            *(manu->salida[manu->tamanio_salida])= *resul;
            
            free(resul);
            manu->tamanio_salida += 1;
            manu->tamanio -= 2;
            
            if(manu->tamanio < 0){
                manu->tamanio=0;
            }
        }     
    }
}

/*
Parametro a : int *
Parametro b : int *
*
Tipo de Retorno: int *
*
Pide memoria para una variable 'resultado' que contendra el valor resultante de la suma
entre a y b, se manejan los casos en que la suma pueda provocar overflow, finalmente retorna 
la  direccion del resultado
*/
int *operar_suma(int *a, int *b){
    long c=(long)*a, d=(long)*b;
    int * resultado = (int *)malloc(sizeof(int));
    
    if((c+d)>INT_MAX){
        *resultado = INT_MAX;
    }

    else if((c+d)<INT_MIN){
        *resultado = INT_MIN;
    }

    else{
        *resultado = (*a)+(*b);
    }

    return resultado; 
}

/*
Parametro a : int *
Parametro b : int *
*
Tipo de Retorno: int *
*
Pide memoria para una variable 'resultado' que contendra el valor resultante de la resta
de a y b, se manejan los casos en que la resta pueda provocar overflow, finalmente retorna 
la direccion del resultado
*/
int *operar_resta(int *a, int *b){
    long c=(long)*a, d=(long)*b;
    int * resultado = (int *)malloc(sizeof(int));
    
    if((c-d)>INT_MAX){
        *resultado = INT_MAX;
    }

    else if((c-d)<INT_MIN){
        *resultado = INT_MIN;
    }

    else{
        *resultado = (*a)-(*b);
    }

    return resultado;  
}

/*
Parametro a : int *
Parametro b : int *
*
Tipo de Retorno: int *
*
Pide memoria para una variable 'resultado' que contendra el valor resultante de la division
de a y b, en caso de division por cero el resultado sera INT_MAX, finalmente retorna 
la direccion del resultado
*/
int *operar_division(int *a, int *b){
    if ((*b)==0){
        int * resultado = (int *)malloc(sizeof(int));
        *resultado = INT_MAX;
        return resultado;
    
    }

    else{
        int * resultado = (int *)malloc(sizeof(int));
        *resultado = (*a)/(*b);
        return resultado;
    }
}

/*
Parametro a : int *
Parametro b : int *
*
Tipo de Retorno: int *
*
Pide memoria para una variable 'resultado' que contendra el valor resultante de la 
multiplicacion de a y b, se manejan los casos en que la multiplicacion pueda 
provocar overflow, finalmente retorna la direccion del resultado
*/
int *operar_multiplicacion(int *a, int *b){
    long c=(long)*a, d=(long)*b;
    int * resultado = (int *)malloc(sizeof(int));
    
    if((c*d)>INT_MAX){
        *resultado = INT_MAX;
    }

    else if((c*d)<INT_MIN){
        *resultado = INT_MIN;
    }

    else{
        *resultado = (*a)*(*b);
    }

    return resultado;  
}