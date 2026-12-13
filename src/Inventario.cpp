#include "Inventario.h"

Inventario::Inventario(int minimo){
    cantidadProductos=0;
    stockMinimo=minimo;
    for(int i=0;i<100;i++){
        productos[i]=0;
    }
}

Inventario::~Inventario(){
    for(int i=0;i<cantidadProductos;i++){
        delete productos[i];
    }
}
