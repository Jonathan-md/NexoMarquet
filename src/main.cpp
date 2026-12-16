#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <fstream>
#include <filesystem>
#include <limits>
#include <stdexcept>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include "Venta.h"
#include "archivos.h"
#include "algoritmos.h"
#include "ProductoPerecedero.h"
#include "ProductoNoPerecedero.h"

using namespace std;

bool leerEntero(int& numero,int minimo){
    string linea;
    while(getline(cin,linea)){
        istringstream entrada(linea);
        char extra;
        if(entrada>>numero && !(entrada>>extra) && numero>=minimo)
            return true;
        cout<<"El valor no es el correcto, intenta otra vez: ";
    }
    return false;
}


string fechaActual(){
    time_t ahora=time(nullptr);
    tm* fecha=localtime(&ahora);
    char texto[11];

    if(fecha==nullptr || strftime(texto,sizeof(texto),"%Y-%m-%d",fecha)==0)
        return "";

    return texto;
}


bool aplicarVenta(Inventario& inventario,const Venta& v){
    const auto& detalles=v.getDetalles();
    size_t i=0;

    for(;i<detalles.size();i++){
        const auto& d=detalles[i];

        if(!inventario.descontarStock(d.getCodigoProducto(),d.getCantidad())){
            while(i>0){
                --i;
                inventario.registrarEntrada(detalles[i].getCodigoProducto(),detalles[i].getCantidad());
            }
            return false;
        }
    }

    return true;
}


string leerTexto(const string& ruta){
    ifstream archivo(ruta);
    if(!archivo)
        throw runtime_error("No se pudo leer "+ruta);

    string linea,texto;
    while(getline(archivo,linea)){
        if(!linea.empty() && linea.back()=='\r')
            linea.pop_back();
        texto+=linea+'\n';
    }
    if(archivo.bad())
        throw runtime_error("Error de lectura");
    return texto;
}

void escribirTexto(const string& ruta,const string& texto){
    ofstream archivo(ruta);
    archivo<<texto;
    archivo.close();
    if(!archivo)
        throw runtime_error("Error de escritura");
}

bool registrarVentaCompleta(Inventario& inventario,const Venta& v,string& id){
    namespace fs=std::filesystem;

    const string rutas[]={
        "data/data-ventas.txt",
        "data/data-detalles.txt",
        "data/data-produtos.txt"
    };

    int respaldados=0,instalados=0;
    bool stockAplicado=false,preparar=false;

    try{
        for(const string& r:rutas){
            if(fs::exists(r+".tmp") || fs::exists(r+".bak"))
                throw runtime_error("Hay un respaldo pendiente: "+r);
        }

        string ventas=leerTexto(rutas[0]);
        string detalles=leerTexto(rutas[1]);
        leerTexto(rutas[2]);
        preparar=true;

        for(long long n=1;;n++){
            ostringstream codigo;
            codigo<<'V'<<setw(3)<<setfill('0')<<n;
            id=codigo.str();

            if(("\n"+ventas).find("\n"+id+";")==string::npos &&
               ("\n"+detalles).find("\n"+id+";")==string::npos)
                break;
        }

        long long total=v.calcularTotal();
        if(total<0 || total>numeric_limits<int>::max())
            throw runtime_error("Total fuera del limite");

        escribirTexto(rutas[0]+".tmp",ventas);
        escribirTexto(rutas[1]+".tmp",detalles);

        RegistroVenta registro{id,v.getFecha(),static_cast<int>(total)};

        if(!guardarVenta(rutas[0]+".tmp",registro))
            throw runtime_error("No se pudo guardar venta");

        ventas+=id+";"+v.getFecha()+";"+to_string(total)+"\n";

        for(const auto& d:v.getDetalles()){
            RegistroDetalleVenta detalle{
                id,d.getCodigoProducto(),d.getCantidad(),
                d.getPrecioUnitarioCentimos()
            };

            if(!guardarDetalleVenta(rutas[1]+".tmp",detalle))
                throw runtime_error("No se pudo guardar detalle");

            detalles+=id+";"+detalle.codigoProducto+";"
                +to_string(detalle.cantidad)+";"
                +to_string(detalle.precioUnitario)+"\n";
        }

        if(leerTexto(rutas[0]+".tmp")!=ventas ||
           leerTexto(rutas[1]+".tmp")!=detalles)
            throw runtime_error("No se pudieron verificar los registros");

        if(!aplicarVenta(inventario,v))
            throw runtime_error("No se pudo descontar stock");

        stockAplicado=true;

        if(!guardarProductosEnArchivo(rutas[2]+".tmp",inventario))
            throw runtime_error("No se pudo guardar stock");

        ostringstream esperado;
        for(int i=0;i<inventario.getCantidadProductos();i++){
            Producto* p=inventario.getProducto(i);
            string fecha=p->getFechaVencimiento();

            if(!fecha.empty() && fecha.back()=='\r')
                fecha.pop_back();

            esperado<<p->getTipo()<<';'<<p->getCodigo()<<';'
                <<p->getNombre()<<';'<<p->getPrecio()<<';'
                <<p->getStock()<<';'<<(p->getActivo()?1:0)<<';'
                <<(fecha.empty()?"N/A":fecha)<<'\n';
        }

        if(leerTexto(rutas[2]+".tmp")!=esperado.str())
            throw runtime_error("No se pudo verificar el stock");

        for(const string& r:rutas){
            fs::rename(r,r+".bak");
            respaldados++;
        }

        for(const string& r:rutas){
            fs::rename(r+".tmp",r);
            instalados++;
        }

    }catch(const exception& e){
        cerr<<e.what()<<endl;
        bool recuperado=true;

        for(int i=0;i<instalados;i++){
            error_code ec;
            fs::remove(rutas[i],ec);
            if(ec) recuperado=false;
        }

        for(int i=0;i<respaldados;i++){
            error_code ec;
            fs::rename(rutas[i]+".bak",rutas[i],ec);
            if(ec) recuperado=false;
        }

        if(stockAplicado){
            for(const auto& d:v.getDetalles()){
                if(!inventario.registrarEntrada(
                    d.getCodigoProducto(),d.getCantidad()))
                    recuperado=false;
            }
        }

        if(!recuperado){
            cerr<<"Error de recuperacion. Conserva los respaldos.\n";
            exit(1);
        }

        if(preparar){
            for(const string& r:rutas){
                error_code ec;
                fs::remove(r+".tmp",ec);
            }
        }
        return false;
    }

    for(const string& r:rutas){
        error_code ec;
        fs::remove(r+".bak",ec);
        if(ec)
            cerr<<"No se pudo borrar el respaldo: "<<r<<endl;
    }
    return true;
}

void nuevaVenta(Inventario& inventario){
    string fecha=fechaActual();

    if(fecha.empty()){
        cout<<"No se pudo obtener la fecha\n";
        return;
    }

    Venta v("BORRADOR",fecha);
    string codigo;
    int cantidad,precio;

    cout<<"\n=== NUEVA VENTA ===\n";

    while(true){
        cout<<"Codigo (Enter para terminar): ";
        if(!getline(cin,codigo))
            return;
        if(codigo.empty())
            break;

        Producto* producto=inventario.buscarProducto(codigo);

        if(producto==nullptr || !producto->getActivo()){
            cout<<"Producto no disponible\n";
            continue;
        }

        if(!producto->puedeVenderse(fecha)){
            cout<<"Producto vencido o sin stock\n";
            continue;
        }

        int reservado=0;
        for(const auto& detalle:v.getDetalles()){
            if(detalle.getCodigoProducto()==codigo)
                reservado+=detalle.getCantidad();
        }

        int disponible=producto->getStock()-reservado;

        if(disponible<=0){
            cout<<"No quedan unidades disponibles\n";
            continue;
        }

        precio=producto->getPrecio();

        cout<<"Producto: "<<producto->getNombre()<<endl;
        cout<<"Precio: S/ "<<fixed<<setprecision(2)
            <<precio/100.0<<endl;
        cout<<"Disponible: "<<disponible<<endl;

        cout<<"Cantidad: ";
        if(!leerEntero(cantidad,1))
            return;

        if(cantidad>disponible || !inventario.validarVenta(codigo,cantidad,fecha)){
            cout<<"Cantidad superior al stock disponible o venta no valida\n";
            continue;
        }

        DetalleVenta d(codigo,cantidad,precio);
        v.agregarDetalle(d);

        cout<<"Subtotal: S/ "<<fixed<<setprecision(2)
            <<d.calcularSubtotal()/100.0<<endl;
    }

    
    if(v.getDetalles().empty()){
        cout<<"No hay productos en el carrito\n";
        return;
    }

    cout<<"\nTotal: S/ "<<fixed<<setprecision(2)
        <<v.calcularTotal()/100.0<<endl;

    string confirmar;
    do{
        cout<<"Confirmar venta? (s/n): ";
        if(!getline(cin,confirmar))
            return;

	if(confirmar=="s" || confirmar=="S"){
	    string id;
	
	    if(registrarVentaCompleta(inventario,v,id))
	        cout<<"Venta "<<id<<" registrada correctamente\n";
	    else
	        cout<<"No se pudo registrar la venta\n";
	
	    return;
	}	

        if(confirmar=="n" || confirmar=="N"){
            cout<<"Venta cancelada\n";
            return;
        }

        cout<<"Escoge s o n\n";
    }while(true);
}


void historialVentas(){
    cout<<"\n=== HISTORIAL DE VENTAS ===\n";

    try{
        string texto=leerTexto("data/data-ventas.txt");
        auto capacidad=count(texto.begin(),texto.end(),'\n');

        if(capacidad>numeric_limits<int>::max())
            throw runtime_error("Demasiados registros");

        vector<RegistroVenta> ventas(capacidad);
        int n=cargarVentas("data/data-ventas.txt",ventas.data(),static_cast<int>(capacidad));

        if(n==0){
            cout<<"No hay ventas registradas\n";
            return;
        }

        cout<<left<<setw(12)<<"Codigo"
            <<setw(16)<<"Fecha"<<"Total (S/)\n";

        for(int i=0;i<n;i++){
            cout<<left<<setw(12)<<ventas[i].idVenta
                <<setw(16)<<ventas[i].fecha
                <<fixed<<setprecision(2)
                <<ventas[i].total/100.0<<endl;
        }

        string id;
        cout<<"Codigo de venta (Enter para volver): ";

        if(!getline(cin,id) || id.empty())
            return;

        int pos=0;
        while(pos<n && ventas[pos].idVenta!=id)
            pos++;

        if(pos==n){
            cout<<"Venta no encontrada\n";
            return;
        }

        texto=leerTexto("data/data-detalles.txt");
        capacidad=count(texto.begin(),texto.end(),'\n');

        if(capacidad>numeric_limits<int>::max())
            throw runtime_error("Demasiados registros");

        vector<RegistroDetalleVenta> detalles(capacidad);
        int m=cargarDetallesVenta("data/data-detalles.txt",detalles.data(),static_cast<int>(capacidad));

        cout<<"\n=== VENTA "<<id<<" ===\n";
        cout<<left<<setw(12)<<"Producto"
            <<setw(10)<<"Cantidad"
            <<setw(14)<<"Precio (S/)"
            <<"Subtotal (S/)\n";

        bool encontrado=false;

        for(int i=0;i<m;i++){
            const auto& d=detalles[i];

            if(d.idVenta!=id)
                continue;

            encontrado=true;

            cout<<left<<setw(12)<<d.codigoProducto
                <<setw(10)<<d.cantidad
                <<setw(14)<<fixed<<setprecision(2)
                <<d.precioUnitario/100.0
                <<(1LL*d.cantidad*d.precioUnitario)/100.0
                <<endl;
        }

        if(!encontrado)
            cout<<"No hay productos registrados para esta venta\n";

        cout<<"Total: S/ "<<fixed<<setprecision(2)
            <<ventas[pos].total/100.0<<endl;

    }catch(const exception& e){
        cout<<e.what()<<endl;
    }
}

void menuInventario(Inventario& inventario){
    string opcion;

    do{
        cout<<"\n=== INVENTARIO ===\n";
        cout<<"1. Ver productos y stock\n";
        cout<<"2. Stock critico\n";
        cout<<"3. Productos vencidos\n";
        cout<<"0. Volver\n";
        cout<<"Escoge algo: ";

        if(!getline(cin,opcion) || opcion=="0")
            return;

        if(opcion=="1")
            inventario.listarProductos();
        else if(opcion=="2")
            inventario.mostrarStockCritico();
        else if(opcion=="3")
            mostrarProductosVencidos(inventario,fechaActual());
        else
            cout<<"incorrecto\n";

    }while(true);
}

void menuBusqueda(Inventario& inventario){
    string opcion,criterio;
    Producto* resultados[100];
    int n;

    do{
        cout<<"\n=== BUSCAR Y ORDENAR ===\n";
        cout<<"1. Buscar por codigo\n";
        cout<<"2. Buscar por nombre\n";
        cout<<"3. Ordenar por precio\n";
        cout<<"4. Ordenar por stock\n";
        cout<<"5. Ordenar por nombre\n";
        cout<<"0. Volver\n";
        cout<<"Escoge algo: ";

        if(!getline(cin,opcion) || opcion=="0")
            return;

        if(opcion=="1"){
            cout<<"Codigo: ";
            if(!getline(cin,criterio))
                return;

            Producto* p=inventario.buscarProducto(criterio);

            if(p!=nullptr)
                p->mostrarDatos();
            else
                cout<<"Producto no encontrado\n";

            continue;
        }

        if(opcion=="2"){
            cout<<"Nombre: ";
            if(!getline(cin,criterio))
                return;

            if(criterio.empty())
                continue;

            n=buscarProductosPorNombre(inventario,criterio,resultados,100);

        }else if(opcion=="3" || opcion=="4" || opcion=="5"){
            string orden;
            cout<<"1. Ascendente / 2. Descendente: ";

            if(!getline(cin,orden))
                return;

            if(orden!="1" && orden!="2"){
                cout<<"incorrecto\n";
                continue;
            }

            n=copiarPunterosInventario(inventario,resultados,100);
            bool ascendente=orden=="1";

            if(opcion=="3")
                ordenarPorPrecio(resultados,n,ascendente);
            else if(opcion=="4")
                ordenarPorStock(resultados,n,ascendente);
            else
                ordenarPorNombre(resultados,n,ascendente);

        }else{
            cout<<"incorrecto\n";
            continue;
        }

        if(n==0)
            cout<<"No hay resultados\n";

        for(int i=0;i<n;i++){
            resultados[i]->mostrarDatos();
            cout<<endl;
        }

    }while(true);
}

void menuReportes(Inventario& inventario){
    cout<<"\n=== REPORTES ===\n";

    try{
        string texto=leerTexto("data/data-ventas.txt");
        auto capacidad=count(texto.begin(),texto.end(),'\n');

        if(capacidad>numeric_limits<int>::max())
            throw runtime_error("Demasiados registros");

        vector<RegistroVenta> ventas(capacidad);
        int n=cargarVentas("data/data-ventas.txt",ventas.data(),static_cast<int>(capacidad));

        texto=leerTexto("data/data-detalles.txt");
        capacidad=count(texto.begin(),texto.end(),'\n');

        if(capacidad>numeric_limits<int>::max())
            throw runtime_error("Demasiados registros");

        vector<RegistroDetalleVenta> detalles(capacidad);
        int m=cargarDetallesVenta("data/data-detalles.txt",detalles.data(),static_cast<int>(capacidad));

        string fecha=fechaActual();

        if(fecha.empty())
            throw runtime_error("Fecha no disponible");

        ostringstream reporte;
        reporte<<fixed<<setprecision(2);
        reporte<<"NEXOMARKET - REPORTE GENERAL\n";
        reporte<<"Fecha: "<<fecha<<'\n';
        reporte<<"Ventas registradas: "<<n<<'\n';
        reporte<<"Total vendido: S/ "<<calcularTotalVentas(ventas.data(),n)/100.0<<'\n';
        reporte<<"Valor del inventario: S/ "<<calcularValorTotalInventario(inventario)/100.0<<'\n';
        reporte<<"Productos vencidos: "<<contarProductosVencidos(inventario,fecha)<<'\n';
        reporte<<"\nUNIDADES VENDIDAS POR PRODUCTO\n";

        for(int i=0;i<inventario.getCantidadProductos();i++){
            Producto* p=inventario.getProducto(i);

            if(p==nullptr)
                continue;

            reporte<<p->getCodigo()<<" - "<<p->getNombre()<<": "
                <<calcularUnidadesVendidasProducto(detalles.data(),m,p->getCodigo())<<'\n';
        }

        cout<<reporte.str();

        string guardar;
        cout<<"Guardar reporte en TXT? (s/n): ";

        if(getline(cin,guardar) && (guardar=="s" || guardar=="S")){
            filesystem::create_directories("reportes");
            escribirTexto("reportes/reporte_general.txt",reporte.str());
            cout<<"Reporte guardado\n";
        }

    }catch(const exception& e){
        cout<<e.what()<<endl;
    }
}

bool fechaValidaProducto(const string& fecha){
    if(fecha.size()!=10 || fecha[4]!='-' || fecha[7]!='-')
        return false;

    for(size_t i=0;i<fecha.size();i++){
        if(i!=4 && i!=7 && (fecha[i]<'0' || fecha[i]>'9'))
            return false;
    }

    int a=stoi(fecha.substr(0,4));
    int m=stoi(fecha.substr(5,2));
    int d=stoi(fecha.substr(8,2));

    if(a<1 || m<1 || m>12 || d<1)
        return false;

    int dias[]={31,28,31,30,31,30,31,31,30,31,30,31};

    if(a%400==0 || (a%4==0 && a%100!=0))
        dias[1]=29;

    return d<=dias[m-1];
}

bool campoProductoValido(const string& texto){
    return texto.find_first_not_of(" \t\r")!=string::npos &&
           texto.find_first_of(";\r\n")==string::npos;
}

void guardarCatalogo(Inventario& inventario){
    const string ruta="data/data-produtos.txt";
    bool temporal=false,respaldo=false;

    try{
        if(filesystem::exists(ruta+".tmp") || filesystem::exists(ruta+".bak"))
            throw runtime_error("Hay un respaldo pendiente");

        leerTexto(ruta);
        temporal=true;

        if(!guardarProductosEnArchivo(ruta+".tmp",inventario))
            throw runtime_error("No se pudo guardar el inventario");

        ostringstream esperado;

        for(int i=0;i<inventario.getCantidadProductos();i++){
            Producto* p=inventario.getProducto(i);
            string fecha=p->getFechaVencimiento();

            if(!fecha.empty() && fecha.back()=='\r')
                fecha.pop_back();

            esperado<<p->getTipo()<<';'<<p->getCodigo()<<';'
                <<p->getNombre()<<';'<<p->getPrecio()<<';'
                <<p->getStock()<<';'<<(p->getActivo()?1:0)<<';'
                <<(fecha.empty()?"N/A":fecha)<<'\n';
        }

        if(leerTexto(ruta+".tmp")!=esperado.str())
            throw runtime_error("No se pudo verificar el inventario");

        filesystem::rename(ruta,ruta+".bak");
        respaldo=true;
        filesystem::rename(ruta+".tmp",ruta);

    }catch(const exception& e){
        cerr<<e.what()<<endl;
        error_code ec;

        if(respaldo){
            filesystem::rename(ruta+".bak",ruta,ec);
            if(ec)
                cerr<<"Conserva el respaldo del inventario\n";
        }

        if(temporal){
            ec.clear();
            filesystem::remove(ruta+".tmp",ec);
        }

        cerr<<"No se guardo el cambio. Reinicia el programa\n";
        exit(1);
    }

    error_code ec;
    filesystem::remove(ruta+".bak",ec);

    if(ec)
        cerr<<"Queda un respaldo pendiente\n";
}

void menuProductos(Inventario& inventario){
    string opcion,codigo,nombre,tipo,fecha;
    int precio,stock;

    do{
        cout<<"\n=== GESTION DE PRODUCTOS ===\n";
        cout<<"1. Registrar producto\n";
        cout<<"2. Listar productos\n";
        cout<<"3. Modificar producto\n";
        cout<<"4. Dar de baja\n";
        cout<<"0. Volver\n";
        cout<<"Escoge algo: ";

        if(!getline(cin,opcion) || opcion=="0")
            return;

        if(opcion=="2"){
            inventario.listarProductos();
            continue;
        }

        if(opcion!="1" && opcion!="3" && opcion!="4"){
            cout<<"incorrecto\n";
            continue;
        }

        cout<<"Codigo: ";
        if(!getline(cin,codigo))
            return;

        if(!campoProductoValido(codigo)){
            cout<<"Codigo incorrecto\n";
            continue;
        }

        Producto* p=inventario.buscarProducto(codigo);

        if(opcion=="1"){
            if(p!=nullptr || inventario.getCantidadProductos()>=100){
                cout<<"Codigo repetido o inventario lleno\n";
                continue;
            }

            cout<<"Nombre: ";
            if(!getline(cin,nombre))
                return;

            if(!campoProductoValido(nombre)){
                cout<<"Nombre incorrecto\n";
                continue;
            }

            cout<<"Precio en centimos: ";
            if(!leerEntero(precio,1))
                return;

            cout<<"Stock inicial: ";
            if(!leerEntero(stock,0))
                return;

            cout<<"1. Perecedero / 2. No perecedero: ";
            if(!getline(cin,tipo))
                return;

            if(tipo=="1"){
                cout<<"Vencimiento (AAAA-MM-DD): ";

                if(!getline(cin,fecha))
                    return;

                if(!fechaValidaProducto(fecha)){
                    cout<<"Fecha incorrecta\n";
                    continue;
                }

                p=new ProductoPerecedero(codigo,nombre,precio,stock,true,fecha);

            }else if(tipo=="2"){
                p=new ProductoNoPerecedero(codigo,nombre,precio,stock,true);

            }else{
                cout<<"Tipo incorrecto\n";
                continue;
            }

            if(!inventario.registrarProducto(p)){
                delete p;
                cout<<"No se pudo registrar\n";
                continue;
            }

            guardarCatalogo(inventario);
            cout<<"Producto registrado\n";

        }else if(p==nullptr){
            cout<<"Producto no encontrado\n";

        }else if(opcion=="3"){
            cout<<"Nuevo nombre: ";
            if(!getline(cin,nombre))
                return;

            if(!campoProductoValido(nombre)){
                cout<<"Nombre incorrecto\n";
                continue;
            }

            cout<<"Nuevo precio en centimos: ";
            if(!leerEntero(precio,1))
                return;

            if(inventario.modificarProducto(codigo,nombre,precio)){
                guardarCatalogo(inventario);
                cout<<"Producto actualizado\n";
            }

        }else{
            string confirmar;
            cout<<"Dar de baja? (s/n): ";

            if(!getline(cin,confirmar))
                return;

            if(confirmar!="s" && confirmar!="S")
                continue;

            if(inventario.darBajaProducto(codigo)){
                guardarCatalogo(inventario);
                cout<<"Producto dado de baja\n";
            }else
                cout<<"No se pudo dar de baja\n";
        }

    }while(true);
}

bool registrarCompraCompleta(Inventario& inventario,RegistroCompra& compra){
    const string rutas[]={
        "data/data-compras.txt",
        "data/data-produtos.txt"
    };

    int respaldados=0,instalados=0;
    bool stockAplicado=false,preparar=false;

    try{
        for(const string& r:rutas){
            if(filesystem::exists(r+".tmp") || filesystem::exists(r+".bak"))
                throw runtime_error("Hay un respaldo pendiente: "+r);
        }

        string texto=leerTexto(rutas[0]);
        leerTexto(rutas[1]);
        preparar=true;

        for(long long n=1;;n++){
            ostringstream codigo;
            codigo<<'C'<<setw(3)<<setfill('0')<<n;
            compra.idCompra=codigo.str();

            if(("\n"+texto).find("\n"+compra.idCompra+";")==string::npos)
                break;
        }

        escribirTexto(rutas[0]+".tmp",texto);

        if(!guardarCompra(rutas[0]+".tmp",compra))
            throw runtime_error("No se pudo guardar compra");

        texto+=compra.idCompra+";"+compra.fecha+";"+compra.codigoProducto+";"
            +to_string(compra.cantidad)+";"+to_string(compra.costoUnitario)+"\n";

        if(leerTexto(rutas[0]+".tmp")!=texto)
            throw runtime_error("No se pudo verificar compra");

        if(!inventario.registrarEntrada(compra.codigoProducto,compra.cantidad))
            throw runtime_error("No se pudo aumentar stock");

        stockAplicado=true;

        if(!guardarProductosEnArchivo(rutas[1]+".tmp",inventario))
            throw runtime_error("No se pudo guardar stock");

        ostringstream esperado;

        for(int i=0;i<inventario.getCantidadProductos();i++){
            Producto* p=inventario.getProducto(i);
            string fecha=p->getFechaVencimiento();

            if(!fecha.empty() && fecha.back()=='\r')
                fecha.pop_back();

            esperado<<p->getTipo()<<';'<<p->getCodigo()<<';'
                <<p->getNombre()<<';'<<p->getPrecio()<<';'
                <<p->getStock()<<';'<<(p->getActivo()?1:0)<<';'
                <<(fecha.empty()?"N/A":fecha)<<'\n';
        }

        if(leerTexto(rutas[1]+".tmp")!=esperado.str())
            throw runtime_error("No se pudo verificar stock");

        for(const string& r:rutas){
            filesystem::rename(r,r+".bak");
            respaldados++;
        }

        for(const string& r:rutas){
            filesystem::rename(r+".tmp",r);
            instalados++;
        }

    }catch(const exception& e){
        cerr<<e.what()<<endl;
        bool recuperado=true;

        for(int i=0;i<instalados;i++){
            error_code ec;
            filesystem::remove(rutas[i],ec);
            if(ec)
                recuperado=false;
        }

        for(int i=0;i<respaldados;i++){
            error_code ec;
            filesystem::rename(rutas[i]+".bak",rutas[i],ec);
            if(ec)
                recuperado=false;
        }

        if(stockAplicado && !inventario.descontarStock(
            compra.codigoProducto,compra.cantidad))
            recuperado=false;

        if(!recuperado){
            cerr<<"Error de recuperacion. Conserva los respaldos.\n";
            exit(1);
        }

        if(preparar){
            for(const string& r:rutas){
                error_code ec;
                filesystem::remove(r+".tmp",ec);
            }
        }

        return false;
    }

    for(const string& r:rutas){
        error_code ec;
        filesystem::remove(r+".bak",ec);

        if(ec)
            cerr<<"Queda un respaldo pendiente: "<<r<<endl;
    }

    return true;
}

void menuCompras(Inventario& inventario){
    string opcion,codigo,confirmar;
    int cantidad,costo;

    do{
        cout<<"\n=== COMPRAS ===\n";
        cout<<"1. Registrar compra\n";
        cout<<"2. Historial de compras\n";
        cout<<"0. Volver\n";
        cout<<"Escoge algo: ";

        if(!getline(cin,opcion) || opcion=="0")
            return;

        if(opcion=="2"){
            try{
                string texto=leerTexto("data/data-compras.txt");
                auto capacidad=count(texto.begin(),texto.end(),'\n');

                if(capacidad>numeric_limits<int>::max())
                    throw runtime_error("Demasiados registros");

                vector<RegistroCompra> compras(capacidad);

                int n=cargarCompras("data/data-compras.txt",
                    compras.data(),static_cast<int>(capacidad));

                cout<<left<<setw(10)<<"Codigo"
                    <<setw(14)<<"Fecha"
                    <<setw(12)<<"Producto"
                    <<setw(10)<<"Cantidad"
                    <<"Costo unit. (S/)\n";

                for(int i=0;i<n;i++){
                    const auto& c=compras[i];

                    cout<<left<<setw(10)<<c.idCompra
                        <<setw(14)<<c.fecha
                        <<setw(12)<<c.codigoProducto
                        <<setw(10)<<c.cantidad
                        <<fixed<<setprecision(2)
                        <<c.costoUnitario/100.0<<endl;
                }

                if(n==0)
                    cout<<"No hay compras registradas\n";

            }catch(const exception& e){
                cout<<e.what()<<endl;
            }

            continue;
        }

        if(opcion!="1"){
            cout<<"incorrecto\n";
            continue;
        }

        cout<<"Codigo: ";
        if(!getline(cin,codigo))
            return;

        Producto* p=inventario.buscarProducto(codigo);

        if(p==nullptr || !p->getActivo()){
            cout<<"Producto no disponible\n";
            continue;
        }

        cout<<"Producto: "<<p->getNombre()<<endl;
        cout<<"Stock actual: "<<p->getStock()<<endl;

        cout<<"Cantidad: ";
        if(!leerEntero(cantidad,1))
            return;

        if(cantidad>numeric_limits<int>::max()-p->getStock()){
            cout<<"Cantidad fuera del limite\n";
            continue;
        }

        cout<<"Costo unitario en centimos: ";
        if(!leerEntero(costo,1))
            return;

        cout<<"Total compra: S/ "<<fixed<<setprecision(2)
            <<(1LL*cantidad*costo)/100.0<<endl;

        cout<<"Confirmar compra? (s/n): ";
        if(!getline(cin,confirmar))
            return;

        if(confirmar!="s" && confirmar!="S"){
            cout<<"Compra cancelada\n";
            continue;
        }

        string fecha=fechaActual();

        if(fecha.empty()){
            cout<<"Fecha no disponible\n";
            continue;
        }

        RegistroCompra compra{"",fecha,codigo,cantidad,costo};

        if(registrarCompraCompleta(inventario,compra))
            cout<<"Compra "<<compra.idCompra
                <<" registrada. Stock: "<<p->getStock()<<endl;
        else
            cout<<"No se pudo registrar compra\n";

    }while(true);
}

int main(){
    Inventario inventario;

    if(cargarProductosDesdeArchivo("data/data-produtos.txt",inventario)==0)
        cout<<"No se cargaron productos\n";

    string opcion;
    do{
        cout<<"\n=== NEXOMARKET ===\n";
        cout<<"1. Gestion de productos\n";
        cout<<"2. Compras\n";
        cout<<"3. Inventario\n";
        cout<<"4. Nueva venta\n";
        cout<<"5. Buscar y ordenar\n";
        cout<<"6. Historial de ventas\n";
        cout<<"7. Reportes\n";
        cout<<"0. Salir\n";
        cout<<"Escoge algo: ";

        if(!getline(cin,opcion))
            break;
        if(opcion=="0")
            break;
        if(opcion=="1")
            menuProductos(inventario);
        else if(opcion=="2")
            menuCompras(inventario);
        else if(opcion=="3")
            menuInventario(inventario);
        else if(opcion=="4")
            nuevaVenta(inventario);
        else if(opcion=="5")
            menuBusqueda(inventario);
        else if(opcion=="6")
            historialVentas();
        else if(opcion=="7")
            menuReportes(inventario);
        else
            cout<<"incorrecto\n";
    }while(true);

    return 0;
}

