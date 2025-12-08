#include "tabla.h"




Tabla consolidar(Tabla t1,Tabla t2, unsigned int inf, unsigned int sup){
    tabla res = crear();
    for (int i = inf; i <= sup ; i++){
        bool en_t1 = definida(i,t1);
        bool en_t2 = definida(i,t2);
        if(en_t1 && en_t2){
            int salario = recuperar(i,t1) + recuperar(i,t2);
            insertar(i,salario,res);
        } else if(en_t1){
            insertar(i,recuperar(i,t1),res);
        }else {
            insertar(i,recuperar(i,t2),res);
        }
    }
    return res;
}


    