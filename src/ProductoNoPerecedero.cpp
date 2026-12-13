#include<iostream>
#include "ProductoNoPerecedero.h"

ProductoNoPerecedero::ProductoNoPerecedero(string cod,string nom,int prec,int st,bool act) : Producto(cod,nom,prec,st,act){
}

bool ProductoNoPerecedero::puedeVenderse(string fechaActual){
    if(getActivo() && getStock()>0){
        return true;
    }
    return false;
}

char ProductoNoPerecedero::getTipo(){
    return 'N';
}

string ProductoNoPerecedero::getFechaVencimiento(){
    return "N/A";
}

void ProductoNoPerecedero::mostrarDatos(){
    Producto::mostrarDatos();
    cout<<"Fecha de vencimiento: N/A"<<endl;
}
