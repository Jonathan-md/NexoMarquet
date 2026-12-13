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

int cargarProductosDesdeArchivo(const string& rutaArchivo, Inventario& inventario) {
    ifstream archivo(rutaArchivo.c_str());
    if (!archivo.is_open()) {
        return 0;
    }

    string linea;
    int cargados = 0;

    while (getline(archivo, linea)) {
        if (linea.empty()) continue;

        string campos[7];
        int numCampos = separarCampos(linea, ';', campos, 7);
        if (numCampos < 6) continue;

        char tipo = campos[0].empty() ? 'N' : campos[0][0];
        string codigo = campos[1];
        string nombre = campos[2];
        int precio = parsearEnteroSeguro(campos[3], 0);
        int stock = parsearEnteroSeguro(campos[4], 0);
        bool activo = (parsearEnteroSeguro(campos[5], 1) != 0);
        string fechaVencimiento = (numCampos >= 7 && !campos[6].empty()) ? campos[6] : "N/A";

        Producto* nuevoProducto = nullptr;

        if (tipo == 'P' || tipo == 'p') {
            string fecha = (fechaVencimiento == "N/A") ? "" : fechaVencimiento;
            nuevoProducto = new ProductoPerecedero(codigo, nombre, precio, stock, activo, fecha);
        } else {
            nuevoProducto = new ProductoNoPerecedero(codigo, nombre, precio, stock, activo);
        }

        if (inventario.registrarProducto(nuevoProducto)) {
            cargados++;
        } else {
            
            delete nuevoProducto;
        }
    }

    archivo.close();
    return cargados;
}

