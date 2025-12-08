#include "../include/socio.h"

struct ColGeneros { // collecion de generos
    int f[MAX_GENEROS_FAVORITOS]; // generos favoritos
    int tope; // tope de generos
};
    
struct rep_socio {
        int ci;
        char n[MAX_NOMBRE_SOCIO];
        char a[MAX_APELLIDO_SOCIO];
        ColGeneros g;
        TFecha fa;
};
 
TSocio crearTSocio(int ci, const char nombre[MAX_NOMBRE_SOCIO], const char apellido[MAX_APELLIDO_SOCIO], nat diaAlta, nat mesAlta, nat anioAlta){
    TSocio nuevo = new rep_socio;
    nuevo->ci = ci;
    strcpy(nuevo->n, nombre); // se usa strcpy por que son arreglos
    strcpy(nuevo->a, apellido);
    nuevo->fa = crearTFecha(diaAlta, mesAlta, anioAlta);
    for(int i = 0; i < MAX_GENEROS_FAVORITOS; i++){
        nuevo->g.f[i]= 0;
    };
    nuevo->g.tope = 0;
    return nuevo;
}

void imprimirTSocio(TSocio socio){
    printf("Socio %d: %s %s\nFecha de alta: ",socio->ci, socio->n, socio->a);
    imprimirTFecha(socio->fa);
    printf("Géneros favoritos: ");
    for(int i = 0; i < socio->g.tope; i++ ){
        if(socio->g.f[i] > 0){
            printf("%d ",socio->g.f[i]);
        }
    }
    printf("\n");
}

void liberarTSocio(TSocio &socio){
    liberarTFecha(socio->fa);
    delete socio;
    socio = NULL;
}

int ciTSocio(TSocio socio){
    return socio->ci;
}
char* nombreTSocio(TSocio socio){
    
    return socio->n;
}

char* apellidoTSocio(TSocio socio){
    return socio->a;
}

TFecha fechaAltaTSocio(TSocio socio){
    return socio->fa;
}

void agregarGeneroFavoritoTSocio(TSocio &socio, int idGenero){
    socio->g.f[socio->g.tope] = idGenero;
    socio->g.tope++;
}

bool tieneGeneroFavoritoTSocio(TSocio socio, int idGenero){
    int i = 0;
    while(i < socio->g.tope && socio->g.f[i] != idGenero ){
        i++;
    };

    return (i < socio->g.tope);
}

int cantidadGenerosFavoritosTSocio(TSocio socio){
    return socio->g.tope;
}

TSocio copiarTSocio(TSocio socio){
    TFecha fecha = copiarTFecha(socio->fa);
    TSocio copia = crearTSocio(socio->ci, socio->n, socio->a, 1, 1, 1); // asingno el dia mes y año de forma auxiliar , libero la fecha auxiliar y asigno la fecha copia
    liberarTFecha(copia->fa);
    copia->fa = fecha;
    for(int i = 0; i <= socio->g.tope; i++){
        if(socio->g.f[i] > 0){
            agregarGeneroFavoritoTSocio(copia, socio->g.f[i]);}
    };
    return copia;
}
