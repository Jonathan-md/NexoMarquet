#include<iostream>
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

bool Inventario::existeProducto(Producto* producto){
    for(int i=0;i<cantidadProductos;i++){
        if(*productos[i]==*producto){
            return true;
        }
    }
    return false;
}

bool Inventario::registrarProducto(Producto* producto){
    if(producto==0){
        return false;
    }

    if(cantidadProductos>=100){
        return false;
    }
    
    if(existeProducto(producto)){
        return false;
    }

    productos[cantidadProductos]=producto;
    cantidadProductos++;

    return true;
}

Producto* Inventario::buscarProducto(string codigo){
    for(int i=0;i<cantidadProductos;i++){
        if(productos[i]->getCodigo()==codigo){
            return productos[i];
        }
    }
    return 0;
}

void Inventario::listarProductos(){
    if(cantidadProductos==0){
        cout<<"No hay productos registrados"<<endl;
        return;
    }
    for(int i=0;i<cantidadProductos;i++){
        cout<<"Producto "<<i+1<<endl;
        productos[i]->mostrarDatos();
        cout<<endl;
    }
}

bool Inventario::modificarProducto(string codigo, string nombre, int precio){
    Producto* producto=buscarProducto(codigo);

    if(producto==0){
        return false;
    }

    if(nombre=="" || precio<=0){
        return false;
    }

    producto->setNombre(nombre);
    producto->setPrecio(precio);
    return true;
}

bool Inventario::darBajaProducto(string codigo){
    Producto* producto=buscarProducto(codigo);

    if(producto==0){
        return false;
    }

    if(!producto->getActivo()){
        return false;
    }
    producto->setActivo(false);
    return true;
}

bool Inventario::registrarEntrada(string codigo, int cantidad){
    Producto* producto=buscarProducto(codigo);

    if(producto==0){
        return false;
    }

    if(!producto->getActivo()){
        return false;
    }

    return producto->aumentarStock(cantidad);
}

bool Inventario::descontarStock(string codigo, int cantidad){
    Producto* producto=buscarProducto(codigo);

    if(producto==0){
        return false;
    }

    if(!producto->getActivo()){
        return false;
    }

    return producto->disminuirStock(cantidad);
}

bool Inventario::validarVenta(string codigo, int cantidad, string fechaActual){
    Producto* producto=buscarProducto(codigo);

    if(producto==0){
        return false;
    }

    if(cantidad<=0 || cantidad>producto->getStock()){
        return false;
    }

    return producto->puedeVenderse(fechaActual);
}

void Inventario::mostrarStockCritico(){
    bool encontrado=false;
    for(int i=0;i<cantidadProductos;i++){
        if(productos[i]->getActivo() && productos[i]->getStock()<=stockMinimo){
            productos[i]->mostrarDatos();
            cout<<endl;
            encontrado=true;
        }
    }

    if(!encontrado){
        cout<<"No hay productos con stock critico."<<endl;
    }
}
