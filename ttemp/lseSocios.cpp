
#include "../include/lseSocios.h"

struct rep_lseSocios {
	TSocio sos;
	rep_lseSocios * sig;
};
// Función para crear un elemento de tipo TLSESocios vacío.
// Devuelve una lista sin elementos.
TLSESocios crearTLSESociosVacia(){
	return NULL;
}
// Función para verificar si una lista de socios es vacía, retorna true si y solo si la lista es vacía.
bool esVaciaTLSESocios(TLSESocios lseSocios){
	return lseSocios == NULL;
}

void imprimirTLSESocios(TLSESocios lseSocios){
	printf("Lista de Socios:\n");
	if (lseSocios != NULL){
		imprimirTSocio(lseSocios->sos);
		while (lseSocios->sig != NULL){
			imprimirTSocio(lseSocios->sig->sos);
			lseSocios = lseSocios->sig;
		}
	}
}
void liberarTLSESocios(TLSESocios &lseSocios){

	TLSESocios aux = lseSocios; 
	while (aux != NULL ){
		liberarTSocio(aux->sos);
		TLSESocios temp = aux;
		aux = aux->sig;
		delete temp;
	}
	lseSocios = NULL;
}


void insertarTLSESocios(TLSESocios &lseSocios, TSocio socio){ 
	TLSESocios nuevo = new rep_lseSocios;
	nuevo->sos = socio;
	if( lseSocios == NULL){// si la lista es vacia
		lseSocios = nuevo;
		nuevo->sig = NULL;
	} else { // la lista no es vacia, hay que buscar donde poner el socio
		//primer caso, si va al principio osea que es el mas antiguo
		if (compararTFechas(fechaAltaTSocio(socio),fechaAltaTSocio(lseSocios->sos)) < 0){
			nuevo->sig = lseSocios;
			lseSocios = nuevo;
		} else { // el socio no es el mas antiguo, busco su lugar
			TLSESocios aux = lseSocios; // defino auxiliar para o modificar el puntero de lseSocios
			while (aux->sig != NULL && compararTFechas(fechaAltaTSocio(socio),fechaAltaTSocio(aux->sig->sos)) >= 0){ // mientras socio mas reciente que el siguiente avanzo, osea busco el primer socio mas reciente q socio
				aux = aux->sig;
			} 
			nuevo->sig = aux->sig;
			aux->sig = nuevo;
		}
	}	
}

bool existeSocioTLSESocios(TLSESocios lseSocios, int ci){
	if (lseSocios != NULL){ //  si no vacia
		if (ci == ciTSocio(lseSocios->sos)){ // si es el primero
			return true;
		} else { // si no es el primero lo busco
			while (lseSocios->sig != NULL && ci != ciTSocio(lseSocios->sig->sos)){
				lseSocios = lseSocios->sig;
				
			}
			return (lseSocios->sig != NULL); // si sali por que encontre el ci, sino llegue al final
		}
	}
	return false;
}

TSocio obtenerSocioTLSESocios(TLSESocios lseSocios, int ci){ // el socio esta en la lista osea la lista a lo menos un socio
		TSocio sos;
		if (ci == ciTSocio(lseSocios->sos)){ // si es el primero
			sos = lseSocios->sos;
		} else { // si no es el primero lo busco
			while (lseSocios->sig != NULL && ci != ciTSocio(lseSocios->sig->sos)){
				lseSocios = lseSocios->sig;
			}
			sos = lseSocios->sig->sos; // como está en la lista siempre encontro el ci
		}
	return sos;
}
// Función para obtener un socio de la lista de socios. 'n' indica el índice desde el 
// inicio (invocar con n = 1 devuelve el primer elemento). 
// PRE: n > 0
// PRE: n es menor o igual a la cantidad de socios en la lista
/* Requisitos específicos de la implementación solicitada: */
// La función es O(n) peor caso, siendo n la cantidad de socios en la lista.
TSocio obtenerNesimoTLSESocios(TLSESocios lseSocios, int n){ // n > 0 entonces hay min 1 socio
	if (n == 1){
		return lseSocios->sos;
	} else {
		int j = 1;
		while (j != n){
			lseSocios = lseSocios->sig;
			j++;
		}
		return lseSocios->sos;
	}

}

nat cantidadTLSESocios(TLSESocios lseSocios){
	nat n = 0;
	if (lseSocios != NULL){
		n++;
		while (lseSocios->sig != NULL){
			n++;
			lseSocios = lseSocios->sig;
		}
	}
	return n;
}
void removerSocioTLSESocios(TLSESocios &lseSocios, int ci){
	TLSESocios aux = lseSocios;
	if (ciTSocio(lseSocios->sos) == ci){
		lseSocios = lseSocios->sig;
		liberarTSocio(aux->sos);
		delete aux;
		aux = NULL;
	} else {
		while (ciTSocio(aux->sig->sos) != ci){ // el socio seguro está en la lista
			aux = aux->sig;
		}
		if (aux->sig->sig == NULL){ // si es el ultimo
			liberarTSocio(aux->sig->sos);
			delete aux->sig;
			aux->sig = NULL;
		} else { // no es el ultimo                       aux -> aux->sig->sig  | aborrar = aux->sig | 
			TLSESocios aborrar = aux->sig;
			aux->sig = aux->sig->sig;
			liberarTSocio(aborrar->sos);
			delete aborrar;
			aborrar = NULL;
		}	
	}
}