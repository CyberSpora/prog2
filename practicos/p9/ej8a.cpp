struct TinfoCP{
    T elem;
    int prio;
}

struct nodoLCP {
    TinfoCP info;
    nodoLCP * sig;
}

typedef nodoLCP * ListaCP;

//Implementacion con listas ordenadas simplemente enlazada
ListaCP crearCP(){
    return NULL;
}

bool esVaciaCP(ListaCP cp){
    return cp == NULL;
}

void insertarCP(T elemento, int p, ListaCP &cp){
    TinfoCP info;
    info.elem = elemento;
    info.prio = p;
    nodoLCP * nuevo = new nodoLCP;
    nuevo->info = info;
    if ((cp == NULL) || (p < cp->info.prio)){
        //insertar al principio
        nuevo->sig = cp;
        cp = nuevo;
    } else {
        nodoLCP * cursor = lista;
        while ((cursor->sig != NULL) && (p >= cursor->sig->info.prio))
            cursor = cursor->sig;
        nuevo->sig = cursor->sig;
        cursor->sig = nuevo;
    }
}

TinfoCP prioritarioCP(ListaCP cp){
    return cp->info;
}

void eliminarPrioritario(ColaPrio &cp){
    nodoLCP * aBorrar = cp;
    cp = cp->sig;
    delete aBorrar;
}