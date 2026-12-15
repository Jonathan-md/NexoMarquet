#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include "Venta.h"
#include "archivos.h"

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

void nuevaVenta(Inventario& inventario){
    Venta v("BORRADOR","pendiente");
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

        precio=producto->getPrecio();

        cout<<"Producto: "<<producto->getNombre()<<endl;
        cout<<"Precio: S/ "<<fixed<<setprecision(2)
            <<precio/100.0<<endl;

        cout<<"Cantidad: ";
        if(!leerEntero(cantidad,1))
            return;

        DetalleVenta d(codigo,cantidad,precio);
        v.agregarDetalle(d);

        cout<<"Subtotal: S/ "<<fixed<<setprecision(2)
            <<d.calcularSubtotal()/100.0<<endl;
    }

    cout<<"Total: S/ "<<fixed<<setprecision(2)
        <<v.calcularTotal()/100.0<<endl;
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
        if(opcion=="4")
            nuevaVenta(inventario);
        else if(opcion.size()==1 && opcion[0]>='1' && opcion[0]<='7')
            cout<<"pendiente\n";
        else
            cout<<"incorrecto\n";

    }while(true);

    return 0;
}

