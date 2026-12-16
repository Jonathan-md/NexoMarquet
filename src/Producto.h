#ifndef PRODUCTO_H
#define PRODUCTO_H
#include<string>
using namespace std;

class Producto{
    protected:
        string codigo;
        string nombre;
        int precio;
        int stock;
        bool activo;

    public:
        Producto(string codigo, string nombre, int precio,int stock, bool activo);
        virtual ~Producto();

        string getCodigo();
        string getNombre();
        int getPrecio();
        int getStock();
        bool getActivo();

        bool setNombre(string nombre);
        bool setPrecio(int precio);
        void setActivo(bool activo);

        bool aumentarStock(int cantidad);
        bool disminuirStock(int cantidad);

        virtual bool puedeVenderse(string fechaActual) = 0;
        virtual char getTipo() = 0;
        virtual string getFechaVencimiento() = 0;

        virtual void mostrarDatos();

        bool operator==(Producto& otro);
};

#endif

