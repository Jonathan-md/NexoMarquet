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

