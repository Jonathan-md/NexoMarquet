#ifndef DETALLEVENTA_H
#define DETALLEVENTA_H
#include <string>
class DetalleVenta{
private:
    std::string codigoProducto;
    int cantidad;
    int precioUnitarioCentimos;
public:
    DetalleVenta(const std::string& codigo,int cantidad,int precio);
    std::string getCodigoProducto() const;
    int getCantidad() const;
    int getPrecioUnitarioCentimos() const;
    long long calcularSubtotal() const;
};
#endif
