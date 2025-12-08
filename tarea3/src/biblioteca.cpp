#include "../include/biblioteca.h"
#include <assert.h>

struct rep_biblioteca {
  TABBLibros ABLibros;
  TLSESocios LSsocios;
  TLDEPrestamos LDprestamos;
  TAGGeneros AGgeneros;
  TColaReservas COeservas;
};

TBiblioteca crearTBiblioteca(){
  TBiblioteca bib = new rep_biblioteca;
  bib->ABLibros = crearTABBLibrosVacio();
  bib->LSsocios = crearTLSESociosVacia();
  bib->LDprestamos = crearTLDEPrestamosVacia();
  bib->AGgeneros = crearTAGGeneros();
  bib->COeservas = crearTColaReservas();
  return bib;
}

void agregarLibroTBiblioteca(TBiblioteca biblioteca, TLibro libro){
  
    insertarLibroTABBLibros(biblioteca->ABLibros,libro);
  
}

void agregarSocioTBiblioteca(TBiblioteca biblioteca, TSocio socio){
  
    insertarTLSESocios(biblioteca->LSsocios,socio);
}

void prestarLibroTBiblioteca(TBiblioteca biblioteca, int ciSocio, int isbnLibro, TFecha fechaPrestamo){
    TLibro lCopia = copiarTLibro(obtenerLibroTABBLibros(biblioteca->ABLibros,isbnLibro));// obtengo el libro y lo copio
    TSocio sCopia = copiarTSocio(obtenerSocioTLSESocios(biblioteca->LSsocios,ciSocio)); // obtengo el socio y lo copio
    insertarTLDEPrestamos(biblioteca->LDprestamos, crearTPrestamo(sCopia,lCopia,fechaPrestamo));
}


bool disponibleLibroTBiblioteca(TBiblioteca biblioteca, int isbnLibro){
    bool estabib = existeLibroTABBLibros(biblioteca->ABLibros,isbnLibro);
    if( estabib){ // si esta el libro
      bool nopres = true;
      nat cantp = cantidadTLDEPrestamos(biblioteca->LDprestamos); 
      nat i = 1;
      while ( i <= cantp && nopres){ // busco en la lista de prestamos mientras el libro no esté prestado
        nopres = ( isbnLibro != isbnTLibro(libroTPrestamo(obtenerNesimoTLDEPrestamos(biblioteca->LDprestamos,i)))); // devuelve true si no está prestado
        i++;
      }
      return nopres; // retorna si no fue prestado
    } else { 
      return false; // si no está en la biblioteca no está disponible
    }
  }
void reservarLibroTBiblioteca(TBiblioteca biblioteca, int ciSocio, int isbnLibro){
  TLibro l = copiarTLibro(obtenerLibroTABBLibros(biblioteca->ABLibros,isbnLibro));
  TSocio s = copiarTSocio(obtenerSocioTLSESocios(biblioteca->LSsocios,ciSocio));
  
  encolarTColaReservas(biblioteca->COeservas,crearTReserva(s,l));
}

void devolverLibroTBiblioteca(TBiblioteca biblioteca, int ciSocio, int isbnLibro, TFecha fechaPrestamo, TFecha fechaDevolucion){
  nat i = 1;
  nat cant = cantidadTLDEPrestamos(biblioteca->LDprestamos);
  TPrestamo p = obtenerPrimeroTLDEPrestamos(biblioteca->LDprestamos);
  while (i <= cant && ciTSocio(socioTPrestamo(p)) != ciSocio && isbnTLibro(libroTPrestamo(p)) != isbnLibro && compararTFechas(fechaPrestamo,fechaRetiroTPrestamo(p)) != 0 ){ // buscar el prestamo a devolver
    i++;
    p = obtenerNesimoTLDEPrestamos(biblioteca->LDprestamos,i);
  }
  // cuando lo encontré lo "devuelvo"
  actualizarFechaDevolucionTPrestamo(p,fechaDevolucion);

}

void imprimirSociosTBiblioteca(TBiblioteca biblioteca){
  imprimirTLSESocios(biblioteca->LSsocios);
}

void imprimirLibrosTBiblioteca(TBiblioteca biblioteca){
  imprimirTABBLibros(biblioteca->ABLibros);

}

void imprimirReservasTBiblioteca(TBiblioteca biblioteca){
  imprimirTColaReservas(biblioteca->COeservas);
}

void imprimirPrestamosTBiblioteca(TBiblioteca biblioteca){
  imprimirTLDEPrestamos(biblioteca->LDprestamos);
}

void agregarGeneroABiblioteca(TBiblioteca biblioteca, int idGeneroPadre, int idGenero, const char nombreGenero[MAX_NOMBRE]) {
  insertarGeneroTAGGeneros(biblioteca->AGgeneros,idGeneroPadre,idGenero,nombreGenero);
}


TABBLibros obtenerLibrosDeGenero(TBiblioteca biblioteca, int idGenero) {
  // TAGGeneros sub = obtenerSubarbolTAGGeneros(biblioteca->AGgeneros,idGenero);
  TAGGeneros sub = obtenerSubarbolTAGGeneros(biblioteca->AGgeneros,idGenero); // obtengo el arbol con idgenero y sus subgeneros
  if (sub != NULL){
    TABBLibros resultado = crearTABBLibrosVacio(); // creo el abb res
    nat cantLibros = cantidadTABBLibros(biblioteca->ABLibros); // obtengo la cantidad de libros en la biblioteca
    for (nat i = 1; i <= cantLibros; i++){ // recorro todos los libros
      TLibro libroActual = obtenerNesimoLibroTABBLibros(biblioteca->ABLibros,i);
      int idGenLibro = idGeneroTLibro(libroActual);
      if (existeGeneroTAGGeneros(sub,idGenLibro)){ // si el genero del libro está en el subarbol
        insertarLibroTABBLibros(resultado, copiarTLibro(libroActual)); // lo agrego al resultado
      }
    }
    return resultado;
  } else {
  return NULL;
 }

}

void liberarTBiblioteca(TBiblioteca &biblioteca) {
  if (biblioteca != NULL){
    // Liberar TODOS los componentes, no usar else if
    if(biblioteca->ABLibros != NULL){
      liberarTABBLibros(biblioteca->ABLibros);
    }
    if(biblioteca->COeservas != NULL){
      liberarTColaReservas(biblioteca->COeservas);
    }
    if(biblioteca->AGgeneros != NULL){
      liberarTAGGeneros(biblioteca->AGgeneros);
    }
    if(biblioteca->LDprestamos != NULL){
      liberarTLDEPrestamos(biblioteca->LDprestamos);
    }
    if(biblioteca->LSsocios != NULL){
      liberarTLSESocios(biblioteca->LSsocios);
    }

    delete biblioteca;
    biblioteca = NULL;
  }
}

