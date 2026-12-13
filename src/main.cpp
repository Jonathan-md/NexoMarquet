#include <iostream>
#include <string>
using namespace std;
int main(){
    string opcion;
    do{
        cout<<"\n=== NEXOMARKET ===\n";
        cout<<"1|> Gestion de productos\n";
        cout<<"2|> Compras\n";
        cout<<"3|> Inventario\n";
        cout<<"4|> Nueva venta\n";
        cout<<"5|> Buscar y ordenar\n";
        cout<<"6|> Historial de ventas\n";
        cout<<"7|> Reportes\n";
        cout<<"0|> Salir\n";
        cout<<"Escoge algo: ";
        if(!getline(cin,opcion))
            break;
        if(opcion=="0")
            break;
        if(opcion.size()==1 && opcion[0]>='1' && opcion[0]<='7')
            cout<<"pendiente\n";
        else
            cout<<"incorrecto\n";
    }while(true);
    return 0;
}
