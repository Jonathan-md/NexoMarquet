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
