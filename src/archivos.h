#ifndef ARCHIVOS_H
#define ARCHIVOS_H

#include <string>
#include "Inventario.h"

using namespace std;

struct RegistroDetalleVenta {
    string idVenta;
    string codigoProducto;
    int cantidad;
    int precioUnitario;
};

struct RegistroVenta {
    string idVenta;
    string fecha;
    int total;
};

struct RegistroCompra {
    string idCompra;
    string fecha;
    string codigoProducto;
    int cantidad;
    int costoUnitario;
};

int cargarProductosDesdeArchivo(const string& rutaArchivo, Inventario& inventario);
bool guardarProductosEnArchivo(const string& rutaArchivo, Inventario& inventario);

int cargarDetallesVenta(const string& rutaArchivo, RegistroDetalleVenta detalles[], int capacidadMaxima);
bool guardarDetalleVenta(const string& rutaArchivo, const RegistroDetalleVenta& detalle);

int cargarVentas(const string& rutaArchivo, RegistroVenta ventas[], int capacidadMaxima);
bool guardarVenta(const string& rutaArchivo, const RegistroVenta& venta);

int cargarCompras(const string& rutaArchivo, RegistroCompra compras[], int capacidadMaxima);
bool guardarCompra(const string& rutaArchivo, const RegistroCompra& compra);

#endif
