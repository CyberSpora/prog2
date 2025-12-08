

struct nodoArbol{
    int dato; // clave
    int ocurrencias; // valor
    nodoArbol *izq,*der;
};

struct RepresentacionMultiset{
    nodoArbol *arbol,*min,*max;
    unsigned int cantidad;
};

typedef RepresentacionMultiset * Multiset ;


Multiset crear (){
    Multiset res = new  RepresentacionMultiset;
    res->t = res->min = res->max = NULL;
    res->cantidad = 0;
    
    return res;
}

nodoArbol*  insertarArbol(nodoArbol*a, int x, int n){
    nodoArbol * nuevo;
    if(a == NULL){
        a = new nodoArbol;
        a->dato = x;
        a->ocurrencias = n;
        a->izq = a->der = NULL;
        nuevo = a;
    } else if(x < a->dato){
        insertarArbol(a->izq,x,n);
    } else if(x> a->dato){
        insertarArbol(a->der,x,n);
    } else{
        a->ocurrencias += n;
        nuevo = NULL;
    }
    
    return nuevo;
}


void insertar ( Multiset & m , int x , int n ){
    nodoArbol* nuevo = insertarArbol(m->arbol,x,n);
    if(nuevo != NULL ){
        if( m->max == NULL && m->min == NULL){
            m->max = m->min = nuevo;
        } else if (x > m->max->dato ){
            m->max = nuevo;
        } else if(x< m->min->dato ){
            m->min = nuevo;
        }
        // m->cantidad ++; si quiero contar elems  distintos
    }
    m->cantidad += n; // si quiero contar repetidos

}

int ocuArbol(nodoArbol *a,int x){
    int res;
    if (a == NULL){
        return 0;
    } else if(x< a->dato){
        res = ocuArbol(a->izq,x);
    } else if(x > a->dato){
        res = ocuArbol(a->der,x);
    }else{
        res = a->ocurrencias;
    }

    return res;
}

int ocurrencias ( Multiset m , int x ){
    return ocuArbol(m->arbol,x);    
}

void eliminar ( Multiset & m , int x , int n ){

}

int cantidad ( Multiset m ){
    return m->cantidad;
}

int min(Multiset m){
    return m->min->dato;

}

int max ( Multiset m ){
    return m->max->dato;
}

void vaciar( Multiset& m){
    for (int i = min(m); i<= max(m);i++)
    int ocu = ocurrencias(m,i);
    if(ocu > 0){
        eliminar (m,i,ocu);
    }
    
}