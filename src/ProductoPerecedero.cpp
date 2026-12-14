#include<iostream>
#include "ProductoPerecedero.h"

ProductoPerecedero::ProductoPerecedero(string cod,string nom,int prec,int st,bool act,string fecha): Producto(cod,nom,prec,st,act){
    fechaVencimiento=fecha;
}

string ProductoPerecedero::getFechaVencimiento(){
    return fechaVencimiento;
}

bool ProductoPerecedero::setFechaVencimiento(string fecha){
    if(fecha!="" && fecha!="N/A"){
        fechaVencimiento=fecha;
        return true;
    }
    return false;
}

bool ProductoPerecedero::puedeVenderse(string fechaActual){
    if(getActivo() && getStock()>0 && fechaActual<=fechaVencimiento){
        return true;
    }
    return false;
}

char ProductoPerecedero::getTipo(){
    return 'P';
}

void ProductoPerecedero::mostrarDatos(){
    Producto::mostrarDatos();
    cout<<"Fecha de vencimiento: "<<fechaVencimiento<<endl;
}
