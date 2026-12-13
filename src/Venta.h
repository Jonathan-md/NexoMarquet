#ifndef VENTA_H
#define VENTA_H
#include "DetalleVenta.h"
#include <vector>
#include <string>
class Venta{
private:
    std::string codigo,fecha;
    std::vector<DetalleVenta> detalles;
public:
    Venta(const std::string& codigo,const std::string& fecha);
    std::string getCodigo() const;
    std::string getFecha() const;
    const std::vector<DetalleVenta>& getDetalles() const;
    void agregarDetalle(const DetalleVenta& detalle);
    long long calcularTotal() const;
};
#endif
