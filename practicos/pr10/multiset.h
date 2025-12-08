



struct RepresentacionMultiset{} ;

typedef RepresentacionMultiset * Multiset ;
// POS : Devuelve el multiset vac í o .
Multiset crear () ;

// POS : Agrega n ocurrencias del elemento x al multiset m . PRE : n >0.
void insertar ( Multiset & m , int x , int n ) ;

// POS : Devuelve la cantidad total de elementos del multiset m (0 si ←-
// m est á vac í o ) .
int cantidad ( Multiset m ) ;

// POS : Devuelve la cantidad de ocurrencias del elemento x del ←-
// multiset m (0 si x no est á en m ) .
int ocurrencias ( Multiset m , int x ) ;

/* POS : Elimina a lo sumo n ocurrencia del elemento x del multiset m .←-
Si ocurrencias (m , x ) <= n entonces en m no quedar á n ocurrencias del←-
elemento x , y se liberar á la memoria correspondiente . */
void eliminar ( Multiset & m , int x , int n ) ;

// POS : Retorna el m í nimo elemento del multiset m ( independientemente←-
// del n ú mero de ocurrencias ) . PRE : m no vac í o .
int min ( Multiset m ) ;

// POS : Retorna el m á ximo elemento del multiset m ( independientemente←-
// del n ú mero de ocurrencias ) . PRE : m no vac í o .
int max ( Multiset m ) ;