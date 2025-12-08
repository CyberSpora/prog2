#ifndef Vot
#define Vot

#include <stdio.h>
#include <stdlib.h>

typedef struct RepVotacion* Votacion;

// PRE: ‘cant’>0. POS: Devuelve el TAD Votacion vacío, para el cual se estiman ‘cant’ listas electorales diferentes.
Votacion crearVotacion (int cant);
// POS: Registra un voto a la lista electoral ‘le’ en ‘v’.
void insertarVoto (Votacion & v, char * le);
// POS: Devuelve la cantidad total de votos registrados en ‘v’.  
int cantidad (Votacion v);
// POS: Devuelve la cantidad de votos que tiene la lista electoral ‘le’ en ‘v’.  
int cantVotos (Votacion v, char * le);
/* PRE: cantidad(v) > 0. POS: Devuelve el nombre de la lista más votada en ‘v’. Si hay empate entre dos o más listas
electorales (más votadas), devuelve el nombre de la primera que llegó a la mayor cantidad de votos. */
char * masVotada (Votacion v);

#endif 