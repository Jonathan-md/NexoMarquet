#ifndef ALGORITMOS_H
#define ALGORITMOS_H

#include <string>
#include "Inventario.h"
#include "archivos.h"

using namespace std;

int copiarPunterosInventario(Inventario& inventario, Producto* destino[], int capacidadMaxima);

void ordenarPorPrecio(Producto* arr[], int n, bool ascendente = true);
void ordenarPorStock(Producto* arr[], int n, bool ascendente = true);
void ordenarPorNombre(Producto* arr[], int n, bool ascendente = true);

int buscarProductosPorNombre(Inventario& inventario, const string& criterio, Producto* resultados[], int capacidadMaxima);

int contarProductosVencidos(Inventario& inventario, const string& fechaActual);
void mostrarProductosVencidos(Inventario& inventario, const string& fechaActual);

long long calcularValorTotalInventario(Inventario& inventario);
long long calcularTotalVentas(const RegistroVenta ventas[], int cantidadVentas);
int calcularUnidadesVendidasProducto(const RegistroDetalleVenta detalles[], int cantidadDetalles, const string& codigoProducto);
#endif