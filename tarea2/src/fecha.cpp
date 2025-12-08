#include "../include/fecha.h"

struct rep_fecha {
    /************ Parte 2.1 ************/
    /*Escriba el código a continuación */
        nat dia, mes, anio;

    /****** Fin de parte Parte 2.1 *****/
};

TFecha crearTFecha(nat dia, nat mes, nat anio) {
    
    /************ Parte 3.1 ************/
    /*Escriba el código a continuación */
    TFecha nuevaFecha = new rep_fecha;
    nuevaFecha->dia = dia;
    nuevaFecha->mes = mes;
    nuevaFecha->anio = anio;


    /****** Fin de parte Parte 3.1 *****/
    return nuevaFecha;
}

void liberarTFecha(TFecha &fecha) {
    /************ Parte 3.3 ************/
    /*Escriba el código a continuación */
    
    delete fecha;
    fecha = NULL;


    /****** Fin de parte Parte 3.3 *****/
}
void imprimirTFecha(TFecha fecha) {
    /************ Parte 3.5 ************/
    /*Escriba el código a continuación */
    printf("%d/%d/%d\n",fecha->dia,fecha->mes,fecha->anio);

    /****** Fin de parte Parte 3.5 *****/
}

TFecha copiarTFecha(TFecha fecha) {
    /************ Parte 3.9 ************/
    /*Escriba el código a continuación */
    /*Recuerde que las funciones auxiliares
     deben declararse antes de ser utilizadas*/
    /*
    TFecha copia = new rep_fecha;
    copia->dia = fecha->dia;
    copia->mes = fecha->mes;
    copia->anio = fecha->anio;
    */
    TFecha copia = crearTFecha(fecha->dia,fecha->mes,fecha->anio);
    return copia;
    /****** Fin de parte Parte 3.9 *****/
}
bool esBisiesto(nat anio){
    if (anio % 4 == 0) {
        if (anio % 100 == 0) {
            if (anio % 400 == 0) {
                return true; // es divisible por 4, 100 y 400 entonces es bisiesto
            } else {
                return false; //  es divisible por 4 y 100, pero no por 400
                }
        } else {
            return true; //  es divisible por 4 pero no por 100 entonces sigue siendo bisiesto
            }
    } else {
        return false; // no divisible por 4
        }

}

nat diasMes(nat mes,nat anio){
    nat dias;
    switch (mes){
        case 1: case 3: case 5: case 7: case 8: case 10: case 12:
            dias = 31;
            break;
        case 4: case 6: case 9: case 11:
            dias = 30;
            break;
        case 2:
            if (esBisiesto(anio)){
                dias = 29;
            } else { 
                dias =28;
            }
        
    }

    return dias;
}

void aumentarTFecha(TFecha &fecha, nat dias) {
    /************ Parte 3.10 ************/
    /*Escriba el código a continuación */
    
    fecha->dia += dias;
    while (fecha->dia > diasMes(fecha->mes, fecha->anio)) {
        fecha->dia -= diasMes(fecha->mes, fecha->anio);
        fecha->mes++;
        if (fecha->mes > 12) {
            fecha->mes = 1;
            fecha->anio++;
        }
    }

    /****** Fin de parte Parte 3.10 *****/
}
    // Compara dos fechas representadas por elementos de tipo TFecha
    // Si 'f1' es mayor que 'f2' (más reciente) retorna 1, si es menor (más antigua) retorna -1,
    // En caso de ser iguales retorna 0. 
    /*
        if f1>f2{
            res = 1; 
        } else if f1<f2 { 
            res = -1; 
        } else {
            res = 0; 
        }
            
    */

int compararTFechas(TFecha fecha1, TFecha fecha2) {
    int res = 0;
    /************ Parte 3.11 ************/
    /*Escriba el código a continuación */
    
    if (fecha1->anio > fecha2->anio) {
        res = 1;
    } else if (fecha1->anio < fecha2->anio) {
        res = -1;
    } else if (fecha1->mes > fecha2->mes) { // fecha1 y fecha2 tienen el mismo anio
        res = 1;
    } else if (fecha1->mes < fecha2->mes) { // fecha1 y fecha2 tienen el mismo anio y mes
        res = -1;
    } else if (fecha1->dia > fecha2->dia) {
        res = 1;
    } else if (fecha1->dia < fecha2->dia) { // fecha1 y fecha2 tienen el mismo anio, mes y dia entonces son iguales
        res = -1;
    } else {
                    res = 0;
    }


    
    /****** Fin de parte Parte 3.11 *****/
    return res;
}
