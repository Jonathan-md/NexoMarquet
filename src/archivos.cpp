#include "archivos.h"
#include "ProductoPerecedero.h"
#include "ProductoNoPerecedero.h"
#include <fstream>
#include <sstream>
#include <iostream>

namespace {
    
    int separarCampos(const string& linea, char delimitador, string campos[], int maxCampos) {
        stringstream ss(linea);
        string item;
        int count = 0;

        while (getline(ss, item, delimitador) && count < maxCampos) {
            campos[count] = item;
            count++;
        }

        
        if (!linea.empty() && linea.back() == delimitador && count < maxCampos) {
            campos[count] = "";
            count++;
        }

        return count;
    }

    int parsearEnteroSeguro(const string& texto, int valorDefecto = 0) {
        if (texto.empty()) return valorDefecto;
        try {
            return stoi(texto);
        } catch (...) {
            return valorDefecto;
        }
    }
}

