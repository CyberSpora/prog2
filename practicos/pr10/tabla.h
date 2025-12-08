#ifndef TABlA_H
#define TABlA_H

typedef unsigned int Clave;
typedef int Valor; 


struct Tabla {};

Tabla crear();

bool definida(Clave t, const Tabla& t);

void insertar(Clave c, Valor v, Tabla&t);

Valor recuperar(Clave c,const Tabla& t);

#endif