#ifndef PRODUCTO_PERECEDERO_H
#define PRODUCTO_PERECEDERO_H
#include<string>
#include "Producto.h"
using namespace std;

class ProductoPerecedero : public Producto{
    private:
        string fechaVencimiento;

    public:
        ProductoPerecedero(string codigo, string nombre,int precio, int stock, bool activo,string fechaVencimiento);
        string getFechaVencimiento();

        bool setFechaVencimiento(string fechaVencimiento);

        bool puedeVenderse(string fechaActual);
        char getTipo();
        void mostrarDatos();
};

#endif

