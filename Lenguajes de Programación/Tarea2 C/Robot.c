#include "Io.h"
#include "Manufactura.h"
#include "Robot.h"
#include "Mundo.h"
#include <stdio.h>
#include <stdlib.h>

/*
Parametro estructura : void *, direccion del robot
Parametro x : int, indicara el indice del arreglo donde se encuentra el robot
*
Tipo de Retorno: No tiene
*
Se encarga de simular 1 tick del robot, por tanto maneja todos los casos de la logica
de paso del robot, en caso de que la siguiente celda sea una maufactura llama a la funcion
interactuar_manufactura, si es una io llama a la funcion interactuar_io, los otros 
casos se manejan directamente en esta funcion
*/
void step_robot(void *estructura, int x){
    
    robot * Robot = (robot*) estructura;
    casilla * celda_siguiente;
    
    if(Robot->direccion == 1){
        celda_siguiente = (casilla*)mundo[x+1];
    }
    
    else if (Robot->direccion == 0){
        celda_siguiente = (casilla*)mundo[x-1];
    }

    if(celda_siguiente->tipo_estructura == 'S' || celda_siguiente->tipo_estructura=='E' ){
        interactuar_io((io *)celda_siguiente->estructura, Robot);
        Robot->direccion = (Robot->direccion==0) ? 1:0;
        ((casilla*)mundo[x])->tipo_estructura = (((casilla*)mundo[x])->tipo_estructura == 'R') ? 'L':'R';
    
    }

    else if (celda_siguiente->tipo_estructura == '+' || celda_siguiente->tipo_estructura == '-' || celda_siguiente->tipo_estructura == '/' || celda_siguiente->tipo_estructura == '*'){
        interactuar_manufactura((manufactura *)celda_siguiente->estructura, Robot);
        Robot->direccion = (Robot->direccion==0) ? 1:0;
        ((casilla*)mundo[x])->tipo_estructura = (((casilla*)mundo[x])->tipo_estructura == 'R') ? 'L':'R';
    }
    
    else if (celda_siguiente->tipo_estructura == '\0'){
        
        celda_siguiente->estructura=((casilla*)mundo[x])->estructura;
        celda_siguiente->tipo_estructura=((casilla*)mundo[x])->tipo_estructura;
        celda_siguiente->step=((casilla*)mundo[x])->step;
        ((casilla*)mundo[x])->step=NULL;
        ((casilla*)mundo[x])->estructura=NULL;
        ((casilla*)mundo[x])->tipo_estructura = '\0';
    
    }
    
    else if (celda_siguiente->tipo_estructura == 'R' || celda_siguiente->tipo_estructura == 'L'){
        
        Robot->direccion = (Robot->direccion==0) ? 1:0;
        ((casilla*)mundo[x])->tipo_estructura = (((casilla*)mundo[x])->tipo_estructura == 'R') ? 'L':'R';
    
    }
    
} 

/*
Parametro manf : manufactura *, direccion de la manufactura
Parametro rob: robot *, direccion del robot
*
Tipo de Retorno: No tiene
*
Gestiona la logica de paso entre el robot y la manufactura, en caso de que el robot
tenga inventario vacio y la manufactura tenga ocupado el inventario "salida", el 
robot tomara el numero que este en el ultimo espacio ocupado en "salida" de la manufactura.
En caso que el robot tenga un numero en su inventario y la manufactura tenga espacio
disponible en "inventario", el robot le pasara el numero a la manufactura y esta lo
guardara en el ultimo espacio disponible de su inventario "inventario".
En otros casos no hace nada.
*/
void interactuar_manufactura(manufactura *manf, robot *rob){
    
    if(rob->tiene_inventario=='V' && manf->tamanio_salida>0 && manf->tamanio_salida<11){
        *(rob->inventario) = *(manf->salida[(manf->tamanio_salida) - 1]);
        rob->tiene_inventario = 'O';
        manf->tamanio_salida -= 1;
    }
    
    else if (rob->tiene_inventario=='O' && manf->tamanio<10){
        *(manf->inventario[manf->tamanio]) = *(rob->inventario);
        manf->tamanio+=1;
        rob->tiene_inventario = 'V';
    }
}

/*
Parametro io: io *, direccion de la estructura io
Parametro rob: robot *, direccion del robot
*
Tipo de Retorno: No tiene
*
Gestiona la logica de paso entre el robot y el io, en caso de que el robot
no tenga inventario y se tope con el io de entrada, el robot tomara un 1. 
Si el robot tiene inventario y se topa con el io de salida, el robot le pasara el 
numero guardado en su inventario y el io lo imprimira por pantalla y lo "destruira".
En otros caso no hace nada.
*/
void interactuar_io(io *io, robot *rob){
    
    if(io->entrada_o_salida=='S' && io->objeto==NULL && rob->tiene_inventario=='O'){
        io->objeto=rob->inventario;
        rob->tiene_inventario='V';
        printf("Numero entregado: %d\n", *(io->objeto));
        io->objeto=NULL;
    }
    
    if(io->entrada_o_salida == 'E' && io->objeto!=NULL && rob->tiene_inventario == 'V'){
        *(rob->inventario)=*(io->objeto);
        rob->tiene_inventario='O';
    }
}