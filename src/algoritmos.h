#ifndef ALGORITMOS_H
#define ALGORITMOS_H

#include <string>
#include <vector>
#include "Venta.h"

class Inventario;
class Producto;

bool esFechaValidaISO(const std::string& fecha);

int copiarPunterosInventario(Inventario& inventario, Producto* destino[], int capacidadMaxima);

void ordenarPorPrecio(Producto* arr[], int n, bool ascendente = true);
void ordenarPorStock(Producto* arr[], int n, bool ascendente = true);
void ordenarPorNombre(Producto* arr[], int n, bool ascendente = true);

int buscarProductosPorNombre(Inventario& inventario, const std::string& criterio,
                             Producto* resultados[], int capacidadMaxima);
Producto* buscarProductoPorCodigo(Inventario& inventario, const std::string& codigo);

int contarProductosVencidos(Inventario& inventario, const std::string& fechaActual);
void mostrarProductosVencidos(Inventario& inventario, const std::string& fechaActual);

long long calcularValorTotalInventario(Inventario& inventario);
long long calcularTotalVentas(const std::vector<Venta>& ventas);
int calcularUnidadesVendidasProducto(const std::vector<Venta>& ventas,
                                     const std::string& codigoProducto);

#endif
