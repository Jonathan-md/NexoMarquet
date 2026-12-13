#include "DetalleVenta.h"
#include <stdexcept>
DetalleVenta::DetalleVenta(const std::string& codigo,int cantidad,int precio)
    :codigoProducto(codigo),cantidad(cantidad),precioUnitarioCentimos(precio){
    if(codigo.empty() || cantidad<=0 || precio<0)
        throw std::invalid_argument("Detalle invalido");
}
std::string DetalleVenta::getCodigoProducto() const{
    return codigoProducto;
}
int DetalleVenta::getCantidad() const{
    return cantidad;
}
int DetalleVenta::getPrecioUnitarioCentimos() const{
    return precioUnitarioCentimos;
}
long long DetalleVenta::calcularSubtotal() const{
    return 1LL*cantidad*precioUnitarioCentimos;
}
