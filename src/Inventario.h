#ifndef INVENTARIO_H
#define INVENTARIO_H
#include <string>
#include "Producto.h"
using namespace std;

class Inventario{
    private:
        Producto* productos[100];
        int cantidadProductos;
        int stockMinimo;
        bool existeProducto(Producto* producto);

    public:
        Inventario(int stockMinimo = 5);
        ~Inventario();
        bool registrarProducto(Producto* producto);
        void listarProductos();

        Producto* buscarProducto(string codigo);
        bool modificarProducto(string codigo, string nombre, int precio);
        bool darBajaProducto(string codigo);
        bool registrarEntrada(string codigo, int cantidad);
        bool descontarStock(string codigo, int cantidad);
        bool validarVenta(string codigo, int cantidad,string fechaActual);

        void mostrarStockCritico();
        int getCantidadProductos();
        int getStockMinimo();
        void setStockMinimo(int stockMinimo);
        Producto* getProducto(int indice);
};

#endif

