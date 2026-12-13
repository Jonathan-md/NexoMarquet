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

