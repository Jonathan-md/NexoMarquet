#include "algoritmos.h"
#include "Inventario.h"

#include <iostream>
#include <cctype>
#include <limits>

namespace {

std::string aMinusculas(const std::string& texto) {
    std::string resultado(texto);
    for (std::string::size_type i = 0; i < resultado.size(); ++i) {
        resultado[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(resultado[i])));
    }
    return resultado;
}

bool diasDeMes(int anio, int mes, int& dias) {
    static const int diasPorMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mes < 1 || mes > 12) return false;
    dias = diasPorMes[mes - 1];
    const bool bisiesto = (anio % 400 == 0) || (anio % 4 == 0 && anio % 100 != 0);
    if (mes == 2 && bisiesto) ++dias;
    return true;
}

void intercambiar(Producto*& a, Producto*& b) {
    Producto* temporal = a;
    a = b;
    b = temporal;
}

} // namespace

bool esFechaValidaISO(const std::string& fecha) {
    if (fecha.size() != 10 || fecha[4] != '-' || fecha[7] != '-') return false;
    int digitos[] = {0, 1, 2, 3, 5, 6, 8, 9};
    for (int i = 0; i < 8; ++i) {
        if (fecha[digitos[i]] < '0' || fecha[digitos[i]] > '9') return false;
    }
    const int anio = (fecha[0] - '0') * 1000 + (fecha[1] - '0') * 100 +
                     (fecha[2] - '0') * 10 + (fecha[3] - '0');
    const int mes = (fecha[5] - '0') * 10 + (fecha[6] - '0');
    const int dia = (fecha[8] - '0') * 10 + (fecha[9] - '0');
    int maximo = 0;
    return anio >= 1 && diasDeMes(anio, mes, maximo) && dia >= 1 && dia <= maximo;
}

int copiarPunterosInventario(Inventario& inventario, Producto* destino[], int capacidadMaxima) {
    if (destino == nullptr || capacidadMaxima <= 0) return 0;
    const int total = inventario.getCantidadProductos();
    int copiados = 0;
    for (int i = 0; i < total && copiados < capacidadMaxima; ++i) {
        Producto* producto = inventario.getProducto(i);
        if (producto != nullptr) destino[copiados++] = producto;
    }
    return copiados;
}

void ordenarPorPrecio(Producto* arr[], int n, bool ascendente) {
    if (arr == nullptr || n <= 1) return;
    for (int limite = n - 1; limite > 0; --limite) {
        bool huboIntercambio = false;
        for (int j = 0; j < limite; ++j) {
            bool cambiar = arr[j] == nullptr && arr[j + 1] != nullptr;
            if (arr[j] != nullptr && arr[j + 1] != nullptr) {
                cambiar = ascendente ? arr[j]->getPrecio() > arr[j + 1]->getPrecio()
                                     : arr[j]->getPrecio() < arr[j + 1]->getPrecio();
            }
            if (cambiar) { intercambiar(arr[j], arr[j + 1]); huboIntercambio = true; }
        }
        if (!huboIntercambio) break;
    }
}

void ordenarPorStock(Producto* arr[], int n, bool ascendente) {
    if (arr == nullptr || n <= 1) return;
    for (int limite = n - 1; limite > 0; --limite) {
        bool huboIntercambio = false;
        for (int j = 0; j < limite; ++j) {
            bool cambiar = arr[j] == nullptr && arr[j + 1] != nullptr;
            if (arr[j] != nullptr && arr[j + 1] != nullptr) {
                cambiar = ascendente ? arr[j]->getStock() > arr[j + 1]->getStock()
                                     : arr[j]->getStock() < arr[j + 1]->getStock();
            }
            if (cambiar) { intercambiar(arr[j], arr[j + 1]); huboIntercambio = true; }
        }
        if (!huboIntercambio) break;
    }
}

void ordenarPorNombre(Producto* arr[], int n, bool ascendente) {
    if (arr == nullptr || n <= 1) return;
    for (int limite = n - 1; limite > 0; --limite) {
        bool huboIntercambio = false;
        for (int j = 0; j < limite; ++j) {
            Producto* a = arr[j];
            Producto* b = arr[j + 1];
            bool cambiar = a == nullptr && b != nullptr;
            if (a != nullptr && b != nullptr) {
                const std::string nombreA = aMinusculas(a->getNombre());
                const std::string nombreB = aMinusculas(b->getNombre());
                cambiar = ascendente ? nombreA > nombreB : nombreA < nombreB;
            }
            if (cambiar) {
                intercambiar(arr[j], arr[j + 1]);
                huboIntercambio = true;
            }
        }
        if (!huboIntercambio) break;
    }
}

int buscarProductosPorNombre(Inventario& inventario, const std::string& criterio,
                             Producto* resultados[], int capacidadMaxima) {
    if (resultados == nullptr || capacidadMaxima <= 0) return 0;
    const std::string criterioNormalizado = aMinusculas(criterio);
    const int total = inventario.getCantidadProductos();
    int encontrados = 0;
    for (int i = 0; i < total && encontrados < capacidadMaxima; ++i) {
        Producto* producto = inventario.getProducto(i);
        if (producto != nullptr &&
            aMinusculas(producto->getNombre()).find(criterioNormalizado) != std::string::npos) {
            resultados[encontrados++] = producto;
        }
    }
    return encontrados;
}

Producto* buscarProductoPorCodigo(Inventario& inventario, const std::string& codigo) {
    if (codigo.empty()) return nullptr;
    return inventario.buscarProducto(codigo);
}

int contarProductosVencidos(Inventario& inventario, const std::string& fechaActual) {
    if (!esFechaValidaISO(fechaActual)) return 0;
    const int total = inventario.getCantidadProductos();
    int vencidos = 0;
    for (int i = 0; i < total; ++i) {
        Producto* producto = inventario.getProducto(i);
        if (producto == nullptr) continue;
        const std::string fechaVencimiento = producto->getFechaVencimiento();
        if (esFechaValidaISO(fechaVencimiento) && fechaVencimiento < fechaActual) ++vencidos;
    }
    return vencidos;
}

void mostrarProductosVencidos(Inventario& inventario, const std::string& fechaActual) {
    if (!esFechaValidaISO(fechaActual)) {
        std::cout << "Fecha invalida. Use formato YYYY-MM-DD.\n";
        return;
    }
    const int total = inventario.getCantidadProductos();
    int encontrados = 0;
    for (int i = 0; i < total; ++i) {
        Producto* producto = inventario.getProducto(i);
        if (producto == nullptr) continue;
        const std::string fechaVencimiento = producto->getFechaVencimiento();
        if (esFechaValidaISO(fechaVencimiento) && fechaVencimiento < fechaActual) {
            producto->mostrarDatos();
            ++encontrados;
        }
    }
    if (encontrados == 0) {
        std::cout << "No hay productos vencidos a la fecha " << fechaActual << ".\n";
    }
}

long long calcularValorTotalInventario(Inventario& inventario) {
    const int total = inventario.getCantidadProductos();
    long long valorTotal = 0;
    for (int i = 0; i < total; ++i) {
        Producto* producto = inventario.getProducto(i);
        if (producto == nullptr || !producto->getActivo()) continue;
        valorTotal += static_cast<long long>(producto->getPrecio()) * producto->getStock();
    }
    return valorTotal;
}

long long calcularTotalVentas(const std::vector<Venta>& ventas) {
    long long suma = 0;
    for (std::size_t i = 0; i < ventas.size(); ++i) suma += ventas[i].calcularTotal();
    return suma;
}

int calcularUnidadesVendidasProducto(const std::vector<Venta>& ventas,
                                     const std::string& codigoProducto) {
    if (codigoProducto.empty()) return 0;
    long long unidades = 0;
    for (std::size_t i = 0; i < ventas.size(); ++i) {
        const std::vector<DetalleVenta>& detalles = ventas[i].getDetalles();
        for (std::size_t j = 0; j < detalles.size(); ++j) {
            if (detalles[j].getCodigoProducto() == codigoProducto && detalles[j].getCantidad() > 0) {
                unidades += detalles[j].getCantidad();
            }
        }
    }
    return unidades > std::numeric_limits<int>::max()
               ? std::numeric_limits<int>::max()
               : static_cast<int>(unidades);
}
