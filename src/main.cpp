#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <ctime>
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
		    if(aplicarVenta(inventario,v))
		        cout<<"Stock actualizado\n";
		    else
		        cout<<"No se pudo realizar la venta\n";
		
		    return;
		}

        if(confirmar=="n" || confirmar=="N"){
            cout<<"Venta cancelada\n";
            return;
        }

        cout<<"Escoge s o n\n";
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
        if(opcion=="4")
            nuevaVenta(inventario);
        else if(opcion.size()==1 && opcion[0]>='1' && opcion[0]<='7')
            cout<<"pendiente\n";
        else
            cout<<"incorrecto\n";

    }while(true);

    return 0;
}

