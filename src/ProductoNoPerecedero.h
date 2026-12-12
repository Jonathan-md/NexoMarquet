#ifndef PRODUCTO_NO_PERECEDERO_H
#define PRODUCTO_NO_PERECEDERO_H
#include<string>
#include "Producto.h"
using namespace std;

class ProductoNoPerecedero : public Producto{
    public:
        ProductoNoPerecedero(string codigo, string nombre,int precio, int stock, bool activo);
        bool puedeVenderse(string fechaActual);
        char getTipo();
        string getFechaVencimiento();
        void mostrarDatos();
};

#endif

