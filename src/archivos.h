#ifndef ARCHIVOS_H
#define ARCHIVOS_H

#include <string>
#include "Inventario.h"

using namespace std;

struct DetalleVenta {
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

// Carga y guardado de detalles de venta (idVenta;codigoProducto;cantidad;precioUnitario)
int cargarDetallesVenta(const string& rutaArchivo, DetalleVenta detalles[], int capacidadMaxima);
bool guardarDetalleVenta(const string& rutaArchivo, const DetalleVenta& detalle);

// Carga y guardado de ventas (idVenta;fecha;total)
int cargarVentas(const string& rutaArchivo, RegistroVenta ventas[], int capacidadMaxima);
bool guardarVenta(const string& rutaArchivo, const RegistroVenta& venta);

// Carga y guardado de compras (idCompra;fecha;codigoProducto;cantidad;costoUnitario)
int cargarCompras(const string& rutaArchivo, RegistroCompra compras[], int capacidadMaxima);
bool guardarCompra(const string& rutaArchivo, const RegistroCompra& compra);

#endif
