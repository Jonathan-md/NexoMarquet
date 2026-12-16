#include "archivos.h"
#include "algoritmos.h"
#include "Inventario.h"
#include "ProductoPerecedero.h"
#include "ProductoNoPerecedero.h"

#include <fstream>
#include <sstream>
#include <limits>
#include <vector>

namespace {

bool separarCamposExactos(const std::string& linea, char delimitador,
                          std::string campos[], int cantidadEsperada) {
    std::stringstream flujo(linea);
    std::string campo;
    int cantidad = 0;

    while (std::getline(flujo, campo, delimitador)) {
        if (cantidad >= cantidadEsperada) return false;
        campos[cantidad++] = campo;
    }

    .
    if (!linea.empty() && linea.back() == delimitador) {
        if (cantidad >= cantidadEsperada) return false;
        campos[cantidad++] = "";
    }
    return cantidad == cantidadEsperada;
}

bool parsearEnteroNoNegativo(const std::string& texto, int& valor) {
    if (texto.empty()) return false;
    int acumulado = 0;
    for (std::string::const_iterator it = texto.begin(); it != texto.end(); ++it) {
        if (*it < '0' || *it > '9') return false;
        const int digito = *it - '0';
        if (acumulado > (std::numeric_limits<int>::max() - digito) / 10) return false;
        acumulado = acumulado * 10 + digito;
    }
    valor = acumulado;
    return true;
}

bool parsearLongNoNegativo(const std::string& texto, long long& valor) {
    if (texto.empty()) return false;
    long long acumulado = 0;
    for (std::string::const_iterator it = texto.begin(); it != texto.end(); ++it) {
        if (*it < '0' || *it > '9') return false;
        const int digito = *it - '0';
        if (acumulado > (std::numeric_limits<long long>::max() - digito) / 10) return false;
        acumulado = acumulado * 10 + digito;
    }
    valor = acumulado;
    return true;
}

bool campoTextoValido(const std::string& texto) {
    return !texto.empty() && texto.find(';') == std::string::npos &&
           texto.find('\n') == std::string::npos && texto.find('\r') == std::string::npos;
}

void quitarCR(std::string& linea) {
    if (!linea.empty() && linea.back() == '\r') linea.pop_back();
}

bool productoSerializable(Producto* producto, std::string& registro) {
    if (producto == nullptr) return false;
    const std::string codigo = producto->getCodigo();
    const std::string nombre = producto->getNombre();
    const int precio = producto->getPrecio();
    const int stock = producto->getStock();
    const char tipo = producto->getTipo();
    std::string fecha = producto->getFechaVencimiento();

    const bool perecedero = tipo == 'P' || tipo == 'p';
    const bool noPerecedero = tipo == 'N' || tipo == 'n';
    if (!campoTextoValido(codigo) || !campoTextoValido(nombre) || precio < 0 || stock < 0 ||
        (!perecedero && !noPerecedero)) return false;
    if (fecha.empty()) fecha = "N/A";
    const bool sinVencimiento = fecha == "N/A";
    if ((sinVencimiento != noPerecedero) ||
        (!sinVencimiento && !esFechaValidaISO(fecha))) return false;

    registro = std::string(1, tipo) + ";" + codigo + ";" + nombre + ";" +
               std::to_string(precio) + ";" + std::to_string(stock) + ";" +
               (producto->getActivo() ? "1" : "0") + ";" + fecha;
    return true;
}

} 

int cargarProductosDesdeArchivo(const std::string& rutaArchivo, Inventario& inventario) {
    std::ifstream archivo(rutaArchivo.c_str());
    if (!archivo.is_open()) return -1;

    std::string linea;
    int cargados = 0;
    while (std::getline(archivo, linea)) {
        quitarCR(linea);
        if (linea.empty()) continue;

        std::string campos[7];
        if (!separarCamposExactos(linea, ';', campos, 7) ||
            !campoTextoValido(campos[1]) || !campoTextoValido(campos[2])) continue;

        int precio = 0, stock = 0, activo = 0;
        if (!parsearEnteroNoNegativo(campos[3], precio) ||
            !parsearEnteroNoNegativo(campos[4], stock) ||
            !parsearEnteroNoNegativo(campos[5], activo) || activo > 1) continue;

        Producto* nuevoProducto = nullptr;
        if (campos[0] == "P" || campos[0] == "p") {
            if (!esFechaValidaISO(campos[6])) continue;
            nuevoProducto = new ProductoPerecedero(campos[1], campos[2], precio, stock,
                                                    activo != 0, campos[6]);
        } else if (campos[0] == "N" || campos[0] == "n") {
            if (campos[6] != "N/A") continue;
            nuevoProducto = new ProductoNoPerecedero(campos[1], campos[2], precio, stock,
                                                      activo != 0);
        } else {
            continue;
        }

        if (inventario.registrarProducto(nuevoProducto)) ++cargados;
        else delete nuevoProducto;
    }
    return archivo.bad() ? -1 : cargados;
}

bool guardarProductosEnArchivo(const std::string& rutaArchivo, Inventario& inventario) {
    const int total = inventario.getCantidadProductos();
    if (total < 0) return false;

    std::vector<std::string> registros;
    registros.reserve(static_cast<std::size_t>(total));
    for (int i = 0; i < total; ++i) {
        std::string registro;
        if (!productoSerializable(inventario.getProducto(i), registro)) return false;
        registros.push_back(registro);
    }

    std::ofstream archivo(rutaArchivo.c_str(), std::ios::trunc);
    if (!archivo.is_open()) return false;
    for (std::size_t i = 0; i < registros.size(); ++i) archivo << registros[i] << '\n';
    return archivo.good();
}

int cargarDetallesVenta(const std::string& rutaArchivo, const std::string& codigoVenta,
                        std::vector<DetalleVenta>& detalles) {
    std::ifstream archivo(rutaArchivo.c_str());
    if (!archivo.is_open()) return -1;
    detalles.clear();
    if (!campoTextoValido(codigoVenta)) return 0;

    std::string linea;
    while (std::getline(archivo, linea)) {
        quitarCR(linea);
        if (linea.empty()) continue;
        std::string campos[4];
        int cantidad = 0, precio = 0;
        if (!separarCamposExactos(linea, ';', campos, 4) || campos[0] != codigoVenta ||
            !campoTextoValido(campos[1]) || !parsearEnteroNoNegativo(campos[2], cantidad) || cantidad == 0 ||
            !parsearEnteroNoNegativo(campos[3], precio)) continue;
        detalles.push_back(DetalleVenta(campos[1], cantidad, precio));
    }
    return archivo.bad() ? -1 : static_cast<int>(detalles.size());
}

bool guardarDetalleVenta(const std::string& rutaArchivo, const std::string& codigoVenta,
                         const DetalleVenta& detalle) {
    const std::string codigoProducto = detalle.getCodigoProducto();
    if (!campoTextoValido(codigoVenta) || !campoTextoValido(codigoProducto) ||
        detalle.getCantidad() <= 0 || detalle.getPrecioUnitarioCentimos() < 0) return false;
    std::ofstream archivo(rutaArchivo.c_str(), std::ios::app);
    if (!archivo.is_open()) return false;
    archivo << codigoVenta << ';' << codigoProducto << ';' << detalle.getCantidad() << ';'
            << detalle.getPrecioUnitarioCentimos() << '\n';
    return archivo.good();
}

int cargarVentas(const std::string& rutaVentas, const std::string& rutaDetalles,
                 std::vector<Venta>& ventas) {
    std::ifstream archivoVentas(rutaVentas.c_str());
    if (!archivoVentas.is_open()) return -1;
    std::ifstream archivoDetalles(rutaDetalles.c_str());
    if (!archivoDetalles.is_open()) return -1;

    std::vector<std::string> lineasDetalles;
    std::string linea;
    while (std::getline(archivoDetalles, linea)) {
        quitarCR(linea);
        if (!linea.empty()) lineasDetalles.push_back(linea);
    }
    if (archivoDetalles.bad()) return -1;

    std::vector<Venta> cargadas;
    while (std::getline(archivoVentas, linea)) {
        quitarCR(linea);
        if (linea.empty()) continue;
        std::string campos[3];
        long long totalGuardado = 0;
        if (!separarCamposExactos(linea, ';', campos, 3) || !campoTextoValido(campos[0]) ||
            !esFechaValidaISO(campos[1]) || !parsearLongNoNegativo(campos[2], totalGuardado)) continue;

        Venta venta(campos[0], campos[1]);
        for (std::size_t i = 0; i < lineasDetalles.size(); ++i) {
            std::string detalleCampos[4];
            int cantidad = 0, precio = 0;
            if (!separarCamposExactos(lineasDetalles[i], ';', detalleCampos, 4) ||
                detalleCampos[0] != campos[0] || !campoTextoValido(detalleCampos[1]) ||
                !parsearEnteroNoNegativo(detalleCampos[2], cantidad) || cantidad == 0 ||
                !parsearEnteroNoNegativo(detalleCampos[3], precio)) continue;
            venta.agregarDetalle(DetalleVenta(detalleCampos[1], cantidad, precio));
        }
        if (venta.calcularTotal() == totalGuardado) cargadas.push_back(venta);
    }
    if (archivoVentas.bad()) return -1;
    ventas.swap(cargadas);
    return static_cast<int>(ventas.size());
}

bool guardarVenta(const std::string& rutaVentas, const std::string& rutaDetalles,
                  const Venta& venta) {
    const std::string codigo = venta.getCodigo();
    const std::string fecha = venta.getFecha();
    const std::vector<DetalleVenta>& detalles = venta.getDetalles();
    if (!campoTextoValido(codigo) || !esFechaValidaISO(fecha) || rutaVentas == rutaDetalles) return false;

    std::vector<std::string> lineasDetalles;
    for (std::size_t i = 0; i < detalles.size(); ++i) {
        const DetalleVenta& detalle = detalles[i];
        const std::string codigoProducto = detalle.getCodigoProducto();
        if (!campoTextoValido(codigoProducto) || detalle.getCantidad() <= 0 ||
            detalle.getPrecioUnitarioCentimos() < 0) return false;
        std::ostringstream linea;
        linea << codigo << ';' << codigoProducto << ';' << detalle.getCantidad() << ';'
              << detalle.getPrecioUnitarioCentimos();
        lineasDetalles.push_back(linea.str());
    }

    std::ofstream archivoVentas(rutaVentas.c_str(), std::ios::app);
    if (!archivoVentas.is_open()) return false;
    std::ofstream archivoDetalles(rutaDetalles.c_str(), std::ios::app);
    if (!archivoDetalles.is_open()) return false;

    archivoVentas << codigo << ';' << fecha << ';' << venta.calcularTotal() << '\n';
    for (std::size_t i = 0; i < lineasDetalles.size(); ++i) archivoDetalles << lineasDetalles[i] << '\n';
    archivoVentas.close();
    archivoDetalles.close();
    return archivoVentas.good() && archivoDetalles.good();
}

int cargarCompras(const std::string& rutaArchivo, RegistroCompra compras[], int capacidadMaxima) {
    std::ifstream archivo(rutaArchivo.c_str());
    if (!archivo.is_open()) return -1;
    if (capacidadMaxima <= 0 || compras == nullptr) return 0;

    std::string linea;
    int count = 0;
    while (std::getline(archivo, linea) && count < capacidadMaxima) {
        quitarCR(linea);
        if (linea.empty()) continue;
        std::string campos[5];
        int cantidad = 0, costo = 0;
        if (!separarCamposExactos(linea, ';', campos, 5) ||
            !campoTextoValido(campos[0]) || !esFechaValidaISO(campos[1]) ||
            !campoTextoValido(campos[2]) || !parsearEnteroNoNegativo(campos[3], cantidad) || cantidad == 0 ||
            !parsearEnteroNoNegativo(campos[4], costo)) continue;
        compras[count].idCompra = campos[0];
        compras[count].fecha = campos[1];
        compras[count].codigoProducto = campos[2];
        compras[count].cantidad = cantidad;
        compras[count].costoUnitario = costo;
        ++count;
    }
    return archivo.bad() ? -1 : count;
}

bool guardarCompra(const std::string& rutaArchivo, const RegistroCompra& compra) {
    if (!campoTextoValido(compra.idCompra) || !esFechaValidaISO(compra.fecha) ||
        !campoTextoValido(compra.codigoProducto) || compra.cantidad <= 0 || compra.costoUnitario < 0) return false;
    std::ofstream archivo(rutaArchivo.c_str(), std::ios::app);
    if (!archivo.is_open()) return false;
    archivo << compra.idCompra << ';' << compra.fecha << ';' << compra.codigoProducto << ';'
            << compra.cantidad << ';' << compra.costoUnitario << '\n';
    return archivo.good();
}
