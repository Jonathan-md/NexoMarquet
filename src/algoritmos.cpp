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

