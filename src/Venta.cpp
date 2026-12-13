#include "Venta.h"
#include <stdexcept>
Venta::Venta(const std::string& codigo,const std::string& fecha):codigo(codigo),fecha(fecha){
    if(codigo.empty() || fecha.empty())
        throw std::invalid_argument("Venta invalida");
}
std::string Venta::getCodigo() const{
    return codigo;
}
std::string Venta::getFecha() const{
    return fecha;
}
const std::vector<DetalleVenta>& Venta::getDetalles() const{
    return detalles;
}
void Venta::agregarDetalle(const DetalleVenta& detalle){
    detalles.push_back(detalle);
}
long long Venta::calcularTotal() const{
    long long total=0;
    for(const auto& d:detalles)
        total+=d.calcularSubtotal();
    return total;
}
