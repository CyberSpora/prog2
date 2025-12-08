#include <iostream>
//#include <algorith.h> para usar std::max(a,b)
typedef unsigned int uint; 

struct nodoAB{
    uint dato;
    nodoAB *izq, *der;
};
typedef nodoAB * AB;
// recurcion , caso base -> caso general
uint contarElems(AB b){
    if (b== NULL){
        return 0; //caso base
    } else {
        return 1 + contarElems(b->izq) + contarElems(b->der); //llamada recursiva para contar los subarboles izquierdos y derechos
    }
}

uint altura(AB b){
    if (b == NULL){
        return 0;
    } else{ 
        uint alturader = altura(b->der);
        uint alturaizq = altura(b->izq);
        //return 1+ max(,)
        if(alturader > alturaizq){
            return 1 + alturader;
        } else{
            return 1 + alturaizq
        }
    }
}

// arboles binarios de busqueda


void insertarABB (uint x, ABB &b){
    if(b == NULL){
        b = new nodoABB;
        b->elem = x;
        b->der = NULL;
        b->izq = NULL;
    } else {
        if (x < b->elem){
            insertarABB(x,b->izq);
        } else{
            insertarABB(x,b->der);
        }
    }
}


nodoABB* maxABB(ABB b){ // ABB no vacio
    while (b->der != NULL){
        b = b->der;
    }
    return b;
}


void removerMaxABB(ABB &b ){
    if(b->der == NULL){
        ABB aux = b;
        b= b->izq;
        delete aux;
    } else {
        removerMaxABB(b->der);
    }

}

bool perteneceABB( uint x, ABB b ){
    if (b != NULL){
        if( b->eleme == x){
            return true;
        } else {
            if (x < b->elem ){
                return perteneceABB(x,b->izq);
            } else {
                return perteneceABB(x,b->der);
            }
        }
    } else {
        return false
    }
}



void removerABB (uint x, ABB &b){
    ABB aux;
    if (b != NULL){
        if(b->elem == x){
            if(b->izq == NULL){
                aux = b;
                b = b->der;
                delete aux;
            } else if (b->der == NULL){
                aux = b;
                b = b->izq;
                delete aux;
            } else {
                b->elem = maxABB(b->izq);
                removerMaxABB(b->izq);
            }
        } // caso base
    } else {
        if (x > b->elem ){
            removerABB(x,b->der);
        } else{
            removerABB(x,b->izq);
        }
    } // paso recursivo
}



void kesimo( uint &k, ABB b, ABB &res){
    res= NULL;
    if (b != NULL && k > 0){
        uint faltan = k;

        kesimo(faltan,b->izq,res);

        if (faltan > 0){
            faltan--;

            if (faltan == 0){
                res = b;
            } else {
                kesimo(faltan,b->der,res);
            }
        }
        k = faltan;
    }

}//----------------

struct EstInfo {
    uint nota ; // dato
    int ci ; // clave
};
struct nodoABB {
    EstInfo info ;
    nodoABB * izq , * der ;
};
typedef nodoABB * ABB ;


ABB filtrado (ABB b, uint cota){
    ABB res,fizq,fder;
    EstInfo imayor;
    if (b != NULL){

        fizq = filtrado(b->izq,cota);
        fder = filtrado(b->der,cota);

        if (cota < b->info.nota){
            res = new nodoABB;
            res->info = b->info;
            res->izq = fizq;
            res->der = fder;
        } else if(fder == NULL){
            res = fizq;
        } else if(fizq == NULL){
            res = fder;
        }else { // fizq != NULL && fder != NULL
            imayor = maxABB(fizq)->info;
            removerMaxABB(fizq);
            res = new nodoABB;
            res->info = imayor;
            res->izq = fizq;
            res->der = fder;
        } else {
            res = NULL;
        }
    return res;
    }
}










