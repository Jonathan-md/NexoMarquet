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

bool guardarProductosEnArchivo(const string& rutaArchivo, Inventario& inventario) {
    ofstream archivo(rutaArchivo.c_str(), ios::trunc);
    if (!archivo.is_open()) {
        return false;
    }

    int total = inventario.getCantidadProductos();
    for (int i = 0; i < total; i++) {
        Producto* p = inventario.getProducto(i);
        if (p == nullptr) continue;

        char tipo = p->getTipo();
        string fechaVenc = p->getFechaVencimiento();
        if (fechaVenc.empty()) {
            fechaVenc = "N/A";
        }

        archivo << tipo << ";"
                << p->getCodigo() << ";"
                << p->getNombre() << ";"
                << p->getPrecio() << ";"
                << p->getStock() << ";"
                << (p->getActivo() ? 1 : 0) << ";"
                << fechaVenc << "\n";
    }

    archivo.close();
    return true;
}
int cargarDetallesVenta(const string& rutaArchivo, RegistroDetalleVenta detalles[], int capacidadMaxima) {
    ifstream archivo(rutaArchivo.c_str());
    if (!archivo.is_open() || capacidadMaxima <= 0) {
        return 0;
    }

    string linea;
    int count = 0;

    while (getline(archivo, linea) && count < capacidadMaxima) {
        if (linea.empty()) continue;

        string campos[4];
        int numCampos = separarCampos(linea, ';', campos, 4);
        if (numCampos < 4) continue;

        detalles[count].idVenta = campos[0];
        detalles[count].codigoProducto = campos[1];
        detalles[count].cantidad = parsearEnteroSeguro(campos[2], 0);
        detalles[count].precioUnitario = parsearEnteroSeguro(campos[3], 0);
        count++;
    }

    archivo.close();
    return count;
}
bool guardarDetalleVenta(const string& rutaArchivo, const RegistroDetalleVenta& detalle) {
    ofstream archivo(rutaArchivo.c_str(), ios::app);
    if (!archivo.is_open()) {
        return false;
    }

    archivo << detalle.idVenta << ";"
            << detalle.codigoProducto << ";"
            << detalle.cantidad << ";"
            << detalle.precioUnitario << "\n";

    archivo.close();
    return true;
}

int cargarVentas(const string& rutaArchivo, RegistroVenta ventas[], int capacidadMaxima) {
    ifstream archivo(rutaArchivo.c_str());
    if (!archivo.is_open() || capacidadMaxima <= 0) {
        return 0;
    }

    string linea;
    int count = 0;

    while (getline(archivo, linea) && count < capacidadMaxima) {
        if (linea.empty()) continue;

        string campos[3];
        int numCampos = separarCampos(linea, ';', campos, 3);
        if (numCampos < 3) continue;

        ventas[count].idVenta = campos[0];
        ventas[count].fecha = campos[1];
        ventas[count].total = parsearEnteroSeguro(campos[2], 0);
        count++;
    }

    archivo.close();
    return count;
}

bool guardarVenta(const string& rutaArchivo, const RegistroVenta& venta) {
    ofstream archivo(rutaArchivo.c_str(), ios::app);
    if (!archivo.is_open()) {
        return false;
    }

    archivo << venta.idVenta << ";"
            << venta.fecha << ";"
            << venta.total << "\n";

    archivo.close();
    return true;
}

int cargarCompras(const string& rutaArchivo, RegistroCompra compras[], int capacidadMaxima) {
    ifstream archivo(rutaArchivo.c_str());
    if (!archivo.is_open() || capacidadMaxima <= 0) {
        return 0;
    }

    string linea;
    int count = 0;

    while (getline(archivo, linea) && count < capacidadMaxima) {
        if (linea.empty()) continue;

        string campos[5];
        int numCampos = separarCampos(linea, ';', campos, 5);
        if (numCampos < 5) continue;

        compras[count].idCompra = campos[0];
        compras[count].fecha = campos[1];
        compras[count].codigoProducto = campos[2];
        compras[count].cantidad = parsearEnteroSeguro(campos[3], 0);
        compras[count].costoUnitario = parsearEnteroSeguro(campos[4], 0);
        count++;
    }

    archivo.close();
    return count;
}

bool guardarCompra(const string& rutaArchivo, const RegistroCompra& compra) {
    ofstream archivo(rutaArchivo.c_str(), ios::app);
    if (!archivo.is_open()) {
        return false;
    }

    archivo << compra.idCompra << ";"
            << compra.fecha << ";"
            << compra.codigoProducto << ";"
            << compra.cantidad << ";"
            << compra.costoUnitario << "\n";

    archivo.close();
    return true;
}