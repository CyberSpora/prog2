bool mismosElementos(Pila &p, Cola &c){
    //utilizar una pila auxiliar para dar vuelta la cola
    Pila cInvertida = crearPila();

    while (!esVaciaQ(c)){
        apilar(primero(c), cInvertida);   
        desencolar(c);
    }
    
    while(!esVaciaPila(p) && !esVaciaPila(cInvertida) && cima(p) == cima(cInvertida)){
        desapilar(p);
        desapilar(cInvertida);
    }

    bool res = esVaciaPila(p) && esVaciaPila(cInvertida);

    while(!esVaciaPila(p))
        desapilar(p);

    while(!esVaciaPila(cInvertida))
        desapilar(cInvertida);

    destruir(cInvertida);

    return res;
}