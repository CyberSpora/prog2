bool indistinguibles( CP cp1 ,CP cp2){
    if( esVacia(cp1) || esVacia(cp2) ){
        return ( esVacia(cp1) && esVacia(cp2)) 
   }else {
        CP c1 = copia(cp1);
        CP c2 = copia(cp2);
        bool iguales = true;

        while (iguales && !esVacia(c1) && ! esVacia(c2) ){ // busco mientras cada nodo es igual 
            iguales = (prioritario(c1) == prioritario(c2));// y no se termino la cp
        }
        /*
        if( iguales ){
            return ( esVacia(c1) && esVacia(c2)) // si son iguales en cada nodo y al final las dos son vacias
        }else { // entonces tienen los mismos elementos en el mismo orden ergo son indistinguibles
            return false; // si encontre un nodo distinto es suficiente para que no sean indistinguibles
        }
        */
       iguales =  iguales && esVacia(c1) &&  esVacia(c2) ; //si tienen cada nodo igual y misma longitud son indistinguibles
       destruir(c1);
       destruir(c2);
       return iguales;
        
   }
}