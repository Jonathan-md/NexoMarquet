#include "algoritmos.h"
#include <iostream>
#include <cctype>

namespace {
    string aMinusculas(const string& texto) {
        string res = texto;
        for (size_t i = 0; i < res.size(); i++) {
            res[i] = static_cast<char>(tolower(static_cast<unsigned char>(res[i])));
        }
        return res;
    }

    void intercambiar(Producto*& a, Producto*& b) {
        Producto* temp = a;
        a = b;
        b = temp;
    }

    // Valida fechas con formato YYYY-MM-DD (comparacion lexicografica valida en ISO)
    bool esFechaValidaISO(const string& fecha) {
        return fecha.size() == 10 &&
               fecha[4] == '-' &&
               fecha[7] == '-' &&
               fecha != "N/A";
    }
}

int copiarPunterosInventario(Inventario& inventario, Producto* destino[], int capacidadMaxima) {
    int total = inventario.getCantidadProductos();
    if (total > capacidadMaxima) {
        total = capacidadMaxima;
    }

    int copiados = 0;
    for (int i = 0; i < total; i++) {
        Producto* p = inventario.getProducto(i);
        if (p != nullptr) {
            destino[copiados] = p;
            copiados++;
        }
    }
    return copiados;
}

void ordenarPorPrecio(Producto* arr[], int n, bool ascendente) {
    if (arr == nullptr || n <= 1) return;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] == nullptr || arr[j + 1] == nullptr) continue;

            int p1 = arr[j]->getPrecio();
            int p2 = arr[j + 1]->getPrecio();

            bool debeIntercambiar = ascendente ? (p1 > p2) : (p1 < p2);
            if (debeIntercambiar) {
                intercambiar(arr[j], arr[j + 1]);
            }
        }
    }
}

void ordenarPorStock(Producto* arr[], int n, bool ascendente) {
    if (arr == nullptr || n <= 1) return;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] == nullptr || arr[j + 1] == nullptr) continue;

            int s1 = arr[j]->getStock();
            int s2 = arr[j + 1]->getStock();

            bool debeIntercambiar = ascendente ? (s1 > s2) : (s1 < s2);
            if (debeIntercambiar) {
                intercambiar(arr[j], arr[j + 1]);
            }
        }
    }
}

void ordenarPorNombre(Producto* arr[], int n, bool ascendente) {
    if (arr == nullptr || n <= 1) return;

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] == nullptr || arr[j + 1] == nullptr) continue;

            string n1 = aMinusculas(arr[j]->getNombre());
            string n2 = aMinusculas(arr[j + 1]->getNombre());

            bool debeIntercambiar = ascendente ? (n1 > n2) : (n1 < n2);
            if (debeIntercambiar) {
                intercambiar(arr[j], arr[j + 1]);
            }
        }
    }
}

int buscarProductosPorNombre(Inventario& inventario, const string& criterio, Producto* resultados[], int capacidadMaxima) {
    if (resultados == nullptr || capacidadMaxima <= 0) return 0;

    string criterioLower = aMinusculas(criterio);
    int total = inventario.getCantidadProductos();
    int encontrados = 0;

    for (int i = 0; i < total && encontrados < capacidadMaxima; i++) {
        Producto* p = inventario.getProducto(i);
        if (p == nullptr) continue;

        string nombreLower = aMinusculas(p->getNombre());
        if (nombreLower.find(criterioLower) != string::npos) {
            resultados[encontrados] = p;
            encontrados++;
        }
    }

    return encontrados;
}

int contarProductosVencidos(Inventario& inventario, const string& fechaActual) {
    if (!esFechaValidaISO(fechaActual)) return 0;

    int total = inventario.getCantidadProductos();
    int vencidos = 0;

    for (int i = 0; i < total; i++) {
        Producto* p = inventario.getProducto(i);
        if (p == nullptr) continue;

        char tipo = p->getTipo();
        if (tipo == 'P' || tipo == 'p') {
            string fechaVenc = p->getFechaVencimiento();
            if (esFechaValidaISO(fechaVenc) && fechaVenc < fechaActual) {
                vencidos++;
            }
        }
    }

    return vencidos;
}

void mostrarProductosVencidos(Inventario& inventario, const string& fechaActual) {
    if (!esFechaValidaISO(fechaActual)) {
        cout << "Fecha invalida. Use formato YYYY-MM-DD.\n";
        return;
    }

    int total = inventario.getCantidadProductos();
    int encontrados = 0;

    for (int i = 0; i < total; i++) {
        Producto* p = inventario.getProducto(i);
        if (p == nullptr) continue;

        char tipo = p->getTipo();
        if (tipo == 'P' || tipo == 'p') {
            string fechaVenc = p->getFechaVencimiento();
            if (esFechaValidaISO(fechaVenc) && fechaVenc < fechaActual) {
                p->mostrarDatos();
                encontrados++;
            }
        }
    }

    if (encontrados == 0) {
        cout << "No hay productos vencidos a la fecha " << fechaActual << ".\n";
    }
}

long long calcularValorTotalInventario(Inventario& inventario) {
    int total = inventario.getCantidadProductos();
    long long valorTotal = 0;

    for (int i = 0; i < total; i++) {
        Producto* p = inventario.getProducto(i);
        if (p == nullptr) continue;

        valorTotal += static_cast<long long>(p->getPrecio()) * static_cast<long long>(p->getStock());
    }

    return valorTotal;
}

long long calcularTotalVentas(const RegistroVenta ventas[], int cantidadVentas) {
    if (ventas == nullptr || cantidadVentas <= 0) return 0;

    long long suma = 0;
    for (int i = 0; i < cantidadVentas; i++) {
        suma += static_cast<long long>(ventas[i].total);
    }
    return suma;
}

int calcularUnidadesVendidasProducto(const DetalleVenta detalles[], int cantidadDetalles, const string& codigoProducto) {
    if (detalles == nullptr || cantidadDetalles <= 0) return 0;

    int unidades = 0;
    for (int i = 0; i < cantidadDetalles; i++) {
        if (detalles[i].codigoProducto == codigoProducto) {
            unidades += detalles[i].cantidad;
        }
    }
    return unidades;
}