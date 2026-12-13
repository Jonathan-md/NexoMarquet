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

