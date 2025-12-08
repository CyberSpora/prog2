#include "../include/libro.h"

struct rep_libro {
    int isbn;
    char ti[MAX_TITULO];
    char noA[MAX_NOMBRE_AUTOR];
    char apA[MAX_APELLIDO_AUTOR];
    char des[MAX_DESCRIPCION];
    int idGeLi;
    TFecha fechaEd;
};

// Crea y retorna un elemento de tipo TLibro con los valores dados
TLibro crearTLibro(int isbn, const char titulo[MAX_TITULO], const char nombreAutor[MAX_NOMBRE_AUTOR], 
    const char apellidoAutor[MAX_APELLIDO_AUTOR], const char descripcion[MAX_DESCRIPCION], int idGeneroLibro, TFecha fechaEdicion){
    TLibro nuevoLibro = new rep_libro;
    
    nuevoLibro->isbn = isbn;
    strcpy(nuevoLibro->ti,titulo); // se usa strcpy por que ti es un arreglo
    strcpy(nuevoLibro->noA,nombreAutor);
    strcpy(nuevoLibro->apA,apellidoAutor);
    strcpy(nuevoLibro->des,descripcion);
    nuevoLibro->idGeLi = idGeneroLibro;

    nuevoLibro->fechaEd = fechaEdicion; 
    
    return nuevoLibro;
}

// Libera la memoria asignada para el libro 'l'
// Debe liberar también la memoria de la fecha asociada
void liberarTLibro(TLibro &l){
    liberarTFecha(l->fechaEd);
    delete l;
    l = NULL;
    

}

// Retorna el isbn del libro 'l'
int isbnTLibro(TLibro l){
    return l->isbn;
}

// Retorna el titulo del libro 'l'
// El titulo retornado comparte memoria con el parámetro. 
char* tituloTLibro(TLibro l){
    return l->ti;
}

// Retorna la descripción del libro 'l'
// La descripción retornada comparte memoria con el parámetro. 
char* descripcionTLibro(TLibro l){
    return l->des; 
}

// Retorna el nombre del autor del libro 'l'
// El nombre retornado comparte memoria con el parámetro. 
char* nombreAutorTLibro(TLibro l){
    return l->noA;
}

// Retorna el apellido del autor del libro 'l'
// El apellido retornado comparte memoria con el parámetro. 
char* apellidoAutorTLibro(TLibro l){
    return l->apA;
}

// Retorna el id del género del libro 'l'
int idGeneroTLibro(TLibro l){
    return l->idGeLi;
}

// Retorna la fecha de edición del libro 'l'.
// La fecha retornada comparte memoria con el parámetro. 
TFecha fechaEdicionTLibro(TLibro l){
    return l->fechaEd;
}

// Imprime la información del libro 'l' en el siguiente formato:
// Libro <isbn> 
// Título: <título>
// Autor: <nombre autor> <apellido autor>
// Descripción: <descripcion>
// Género: <id género>
// Fecha de edición: <fecha de edición>
void imprimirTLibro(TLibro l){
    printf("Libro %d\nTítulo: %s\nAutor: %s %s\nDescripción: %s\nGénero: %d\nFecha de edición: ",l->isbn,l->ti,l->noA,l->apA,l->des,l->idGeLi);
    imprimirTFecha(l->fechaEd);
    
}

// Retorna una copia del libro 'l' que no comparte memoria con el parámetro.
TLibro copiarTLibro(TLibro l){
    TFecha fechaCopia = copiarTFecha(l->fechaEd);
    TLibro copiaL = crearTLibro(l->isbn,l->ti,l->noA,l->apA,l->des,l->idGeLi,fechaCopia);
    return copiaL; //copiaLibro;
}
