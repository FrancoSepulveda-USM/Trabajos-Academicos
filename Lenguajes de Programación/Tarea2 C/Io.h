#ifndef COFRE_H
#define COFRE_H


typedef struct io
{
    int *objeto;
    char entrada_o_salida;
} io;

extern io entrada;
extern io salida;
#endif