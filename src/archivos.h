#ifndef ARCHIVOS_H
#define ARCHIVOS_H

#include <string>
#include <vector>
#include "Venta.h"

class Inventario;


struct RegistroCompra {
    std::string idCompra;
    std::string fecha;
    std::string codigoProducto;
    int cantidad;
    int costoUnitario;
};

int cargarProductosDesdeArchivo(const std::string& rutaArchivo, Inventario& inventario);
bool guardarProductosEnArchivo(const std::string& rutaArchivo, Inventario& inventario);

int cargarDetallesVenta(const std::string& rutaArchivo, const std::string& codigoVenta,
                        std::vector<DetalleVenta>& detalles);
bool guardarDetalleVenta(const std::string& rutaArchivo, const std::string& codigoVenta,
                         const DetalleVenta& detalle);

int cargarVentas(const std::string& rutaVentas, const std::string& rutaDetalles,
                 std::vector<Venta>& ventas);
bool guardarVenta(const std::string& rutaVentas, const std::string& rutaDetalles,
                  const Venta& venta);

int cargarCompras(const std::string& rutaArchivo, RegistroCompra compras[], int capacidadMaxima);
bool guardarCompra(const std::string& rutaArchivo, const RegistroCompra& compra);

#endif
