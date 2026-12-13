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

int Inventario::getCantidadProductos(){
    return cantidadProductos;
}

int Inventario::getStockMinimo(){
    return stockMinimo;
}

void Inventario::setStockMinimo(int minimo){
    if(minimo>=0){
        stockMinimo=minimo;
    }
}

Producto* Inventario::getProducto(int indice){
    if(indice>=0 && indice<cantidadProductos){
        return productos[indice];
    }
    return 0;
}
