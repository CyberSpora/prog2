#include "tabla1.h"

// se asume la implementacion de las funciones salvo Union
// Tabla dom int -> float im

// cantidad(res) = cantidad(t1) + cantidad(t2) + 1;
// t1 y t2 no deben modificarse
// dadas dos tablas t1 y t2 de tipo Tabla retorne la unión de t1 y t2
// excluyendo a las correspondencias que tienen para un mismo valor del domino imágenes diferentes en t1 y t2
Tabla Union(Tabla t1 , Tabla t2){
    Tabla res = copia(t1 ,cantidad(t1) + cantidad(t2) + 1); // hago una copia de la t1 para sumarle lo de t2
    Tabla ct2 = copia(t2,cantidad(t2)+1); // copia de t2 para no modificar
    
    int Mint2; // minimo valor de t2
    float MinImt2; // imagen del minimo valor de t2
    // iterar comparando la imagen del minimo de t2 con el correspondiente en t1 
    while(cantiad(ct2) > 0){
        Mint2 = minimo(ct2);
        MinImt2 = (recuperar(Mint2,ct2));
        if( ! pertenece(Mint2,res) ){ // si no está lo inserto 
            insertar(Mint2, MinImt2,res);
        } else if(MinImt2 != recuperar(Mint2,res)){// si mint2 está en t1 y pero tiene im distinta lo borro de t1
            eliminar(Mint2,res);
        }

        eliminar(Mint2,ct2);
    }
    
    destruir(ct2);// borro la copia despues de recorrerla
    
    return res;
}


