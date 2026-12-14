#include<iostream>
#include "Producto.h"

Producto::Producto(string cod, string nom, int prec, int st, bool act){
    codigo=cod;
    nombre=nom;
    precio=prec;
    stock=st;
    activo=act;
}

Producto::~Producto(){

}

string Producto::getCodigo(){
    return codigo;
}

string Producto::getNombre(){
    return nombre;
}

int Producto::getPrecio(){
    return precio;
}

int Producto::getStock(){
    return stock;
}

bool Producto::getActivo(){
    return activo;
}

bool Producto::setNombre(string nom){
    if(nom!=""){
        nombre=nom;
        return true;
    }
    return false;
}

bool Producto::setPrecio(int prec){
    if(prec>0){
        precio=prec;
        return true;
    }
    return false;
}

void Producto::setActivo(bool act){
    activo=act;
}

bool Producto::aumentarStock(int cantidad){
    if(cantidad>0){
        stock+=cantidad;
        return true;
    }
    return false;
}

bool Producto::disminuirStock(int cantidad){
    if(cantidad>0 && cantidad<=stock){
        stock-=cantidad;
        return true;
    }
    return false;
}

void Producto::mostrarDatos(){
    cout<<"Codigo: "<<codigo<<endl;
    cout<<"Nombre: "<<nombre<<endl;
    cout<<"Precio: S/ "<<precio/100.0<<endl;
    cout<<"Stock: "<<stock<<endl;

    if(activo){
        cout<<"Estado: Activo"<<endl;
    }else{
        cout<<"Estado: Inactivo"<<endl;
    }
}

bool Producto::operator==(Producto& otro){
    return codigo==otro.codigo;
}
