#include "MenuVisual.h"
#include <iostream>
#include <string>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

namespace MenuVisual {
namespace {
const char* BLANCO = "\033[97m";
const char* AMARILLO = "\033[93m";
const char* AZUL = "\033[94m";
const char* VERDE = "\033[92m";
const char* CIAN = "\033[96m";
const char* MAGENTA = "\033[95m";
const char* ROJO = "\033[91m";
const char* DORADO = "\033[33m";
const char* RESET = "\033[0m";

void cabecera(const char* color){
    cout << BLANCO   << "========================================================================================================================" << RESET << '\n';
    cout << DORADO   << "    _________   _______" << BLANCO << R"(      _   _                __  __            _        _    )" << DORADO  << " ________________" << RESET << '\n';
    cout << DORADO   << "   |  _  _  |  |  _ _ |" << BLANCO << R"(     | \ | | _____  _____ |  \/  | __ _ _ __| | _____| |_  )" << DORADO  << " |  .-. .-|| |___|" << RESET << '\n';
    cout << AMARILLO << "   | [_][_] |  | [|_|]|" << BLANCO << R"(     |  \| |/ _ \ \/ / _ \| |\/| |/ _` | '__| |/ / _ \ __| )" << CIAN    << " |  | | | || | S/|" << RESET << '\n';
    cout << VERDE    << "   |  [] [] |  |  []  |" << BLANCO << R"(     | |\  |  __/>  < (_) | |  | | (_| | |  |   <  __/ |_  )" << MAGENTA << " |  |_| |_|  |___|" << RESET << '\n';
    cout << DORADO   << "   |________|  |______|" << BLANCO << R"(     |_| \_|\___/_/\_\___/|_|  |_|\__,_|_|  |_|\_\___|\__| )" << DORADO  <<R"( |_________| /___\)" << RESET << '\n';
    cout << color    << "========================================================================================================================" << RESET << '\n';
}

void pie(const char* color, const string& mensaje){
    cout << color << "========================================================================================================================" << RESET << '\n';
    cout << VERDE << " >>  " << BLANCO << mensaje << ' ' << RESET;
}
}

void iniciar(){
#ifdef _WIN32
    HANDLE consola = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modo = 0;
    if(!GetConsoleMode(consola, &modo) ||
       !SetConsoleMode(consola, modo | 0x0004)){
        BLANCO = AMARILLO = AZUL = VERDE = CIAN = MAGENTA = ROJO = DORADO = RESET = "";
        return;
    }
#endif
}

void limpiarPantalla(){
#ifdef _WIN32
    system("cls");
#else
    cout << "\033[2J\033[H";
#endif
}

void principal(){
    cabecera(BLANCO);

    cout << BLANCO << " +------------------------------------+  +------------------------------------+  +------------------------------------+" << RESET << '\n';
    cout << BLANCO   << " |" << AMARILLO << R"(      1. Gestion de productos       )" << BLANCO   << "|  |" << AZUL     << R"(             2. Compras             )" << BLANCO   << "|  |" << VERDE    << R"(           3. Inventario            )" << BLANCO   << "|" << RESET << '\n';
    cout << BLANCO   << " |" << AMARILLO << R"(               ___________          )" << BLANCO   << "|  |" << AZUL     << R"(        ___                         )" << BLANCO   << "|  |" << VERDE    << R"(                                    )" << BLANCO   << "|" << RESET << '\n';
    cout << BLANCO   << " |" << AMARILLO << R"(              /___/______/|         )" << BLANCO   << "|  |" << AZUL     << R"(           \_____________           )" << BLANCO   << "|  |" << VERDE    << R"(            _____       _/=\_       )" << BLANCO   << "|" << RESET << '\n';
    cout << BLANCO   << " |" << AMARILLO << R"(             /___/______/ |         )" << BLANCO   << "|  |" << AZUL     << R"(       ---  \|__|__|__|_/           )" << BLANCO   << "|  |" << VERDE    << R"(           | '^' |     |v ---|      )" << BLANCO   << "|" << RESET << '\n';
    cout << BLANCO   << " |" << AMARILLO << R"(            |    |      | |         )" << BLANCO   << "|  |" << AZUL     << R"(      ---    \__|__|__|/            )" << BLANCO   << "|  |" << VERDE    << R"(         __|_____|__   |v ---|      )" << BLANCO   << "|" << RESET << '\n';
    cout << BLANCO   << " |" << AMARILLO << R"(            |    | |||| | /         )" << BLANCO   << "|  |" << AZUL     << R"(       ---    \_______/             )" << BLANCO   << "|  |" << VERDE    << R"(        | '^' | '^' |  |v ---|      )" << BLANCO   << "|" << RESET << '\n';
    cout << BLANCO   << " |" << AMARILLO << R"(            |____|______|/          )" << BLANCO   << "|  |" << AZUL     << R"(                O   O               )" << BLANCO   << "|  |" << VERDE    << R"(        |_____|_____|  '-----'      )" << BLANCO   << "|" << RESET << '\n';
    cout << BLANCO << " +------------------------------------+  +------------------------------------+  +------------------------------------+" << RESET << '\n';
    cout << BLANCO << " +------------------------------------+  +------------------------------------+  +------------------------------------+" << RESET << '\n';
    cout << BLANCO   << " |" << CIAN     << R"(           4. Nueva venta           )" << BLANCO   << "|  |" << MAGENTA  << R"(        5. Buscar y ordenar         )" << BLANCO   << "|  |" << ROJO     << R"(       6. Historial de ventas       )" << BLANCO   << "|" << RESET << '\n';
    cout << BLANCO   << " |" << CIAN     << R"(                .------.            )" << BLANCO   << "|  |" << MAGENTA  << R"(           _  __       __           )" << BLANCO   << "|  |" << ROJO     << R"(            .-----------.           )" << BLANCO   << "|" << RESET << '\n';
    cout << BLANCO   << " |" << CIAN     << R"(                | S/   |            )" << BLANCO   << "|  |" << MAGENTA  << R"(         _|=||==|    / __ \         )" << BLANCO   << "|  |" << ROJO     << R"(            |   $  ---  |           )" << BLANCO   << "|" << RESET << '\n';
    cout << BLANCO   << " |" << CIAN     << R"(             ___|______|___         )" << BLANCO   << "|  |" << MAGENTA  << R"(        |=| ||  |   | (    |        )" << BLANCO   << "|  |" << ROJO     << R"(            | --------  | __        )" << BLANCO   << "|" << RESET << '\n';
    cout << BLANCO   << " |" << CIAN     << R"(            / [] [] [] [] /|        )" << BLANCO   << "|  |" << MAGENTA  << R"(        |_|_||__|    \ __ /         )" << BLANCO   << "|  |" << ROJO     << R"(            | -------   /    \      )" << BLANCO   << "|" << RESET << '\n';
    cout << BLANCO   << " |" << CIAN     << R"(           /_[]_[]_[]_[]_/ |        )" << BLANCO   << "|  |" << MAGENTA  << R"(        |o|o||__|        \          )" << BLANCO   << "|  |" << ROJO     << R"(            | -----    |  |_  |     )" << BLANCO   << "|" << RESET << '\n';
    cout << BLANCO   << " |" << CIAN     << R"(           |______O______|/         )" << BLANCO   << "|  |" << MAGENTA  << R"(                          \\        )" << BLANCO   << "|  |" << ROJO     << R"(            |/\/\/\/\/\/\ __ /      )" << BLANCO   << "|" << RESET << '\n';
    cout << BLANCO << " +------------------------------------+  +------------------------------------+  +------------------------------------+" << RESET << '\n';
    cout << BLANCO << "                       +---------------------------------+    " << ROJO << "+---------------------------------+" << RESET << '\n';
    cout << BLANCO << "                       |       [|||]  7. Reportes        |    " << ROJO << "|         [ O ]  0. Salir         |" << RESET << '\n';
    cout << BLANCO << "                       +---------------------------------+    " << ROJO << "+---------------------------------+" << RESET << '\n';
    cout << VERDE << " >>  " << BLANCO << "Escoge una opcion: " << RESET;
}

void productos(){
    cabecera(AMARILLO);

    cout << AMARILLO << "                                               <  GESTION DE PRODUCTOS  >" << RESET << '\n';
    cout << '\n';
    cout << AMARILLO << " +------------------------------------+  +------------------------------------+  +------------------------------------+" << RESET << '\n';
    cout << AMARILLO << " |" << AMARILLO << R"(       1. Registrar producto        )" << AMARILLO << "|  |" << CIAN     << R"(        2. Listar productos         )" << AMARILLO << "|  |" << MAGENTA  << R"(       3. Modificar producto        )" << AMARILLO << "|" << RESET << '\n';
    cout << AMARILLO << " |" << AMARILLO << R"(                 .---.              )" << AMARILLO << "|  |" << CIAN     << R"(               .----------.         )" << AMARILLO << "|  |" << MAGENTA  << R"(                      /\            )" << AMARILLO << "|" << RESET << '\n';
    cout << AMARILLO << " |" << AMARILLO << R"(                 |   |              )" << AMARILLO << "|  |" << CIAN     << R"(               | [ ] ---- |         )" << AMARILLO << "|  |" << MAGENTA  << R"(                     /  \           )" << AMARILLO << "|" << RESET << '\n';
    cout << AMARILLO << " |" << AMARILLO << R"(             .---+   +---.          )" << AMARILLO << "|  |" << CIAN     << R"(               | [x] ---- |         )" << AMARILLO << "|  |" << MAGENTA  << R"(               _____/  /            )" << AMARILLO << "|" << RESET << '\n';
    cout << AMARILLO << " |" << AMARILLO << R"(             |           |          )" << AMARILLO << "|  |" << CIAN     << R"(               | [x] ---- |         )" << AMARILLO << "|  |" << MAGENTA  << R"(              |    /  / |           )" << AMARILLO << "|" << RESET << '\n';
    cout << AMARILLO << " |" << AMARILLO << R"(             `---+   +---'          )" << AMARILLO << "|  |" << CIAN     << R"(               | [ ] ---- |         )" << AMARILLO << "|  |" << MAGENTA  << R"(              |   /__/  |           )" << AMARILLO << "|" << RESET << '\n';
    cout << AMARILLO << " |" << AMARILLO << R"(                 `---'              )" << AMARILLO << "|  |" << CIAN     << R"(               `----------'         )" << AMARILLO << "|  |" << MAGENTA  << R"(              |_________|           )" << AMARILLO << "|" << RESET << '\n';
    cout << AMARILLO << " +------------------------------------+  +------------------------------------+  +------------------------------------+" << RESET << '\n';
    cout << AMARILLO << "                     +------------------------------------+  +------------------------------------+" << RESET << '\n';
    cout << AMARILLO << "                     |" << ROJO     << R"(           4. Dar de baja           )" << AMARILLO << "|  |" << BLANCO   << R"(             0. Volver              )" << AMARILLO << "|" << RESET << '\n';
    cout << AMARILLO << "                     |" << ROJO     << R"(                 .-------.          )" << AMARILLO << "|  |" << BLANCO   << R"(                    __              )" << AMARILLO << "|" << RESET << '\n';
    cout << AMARILLO << "                     |" << ROJO     << R"(                 |  X X  |          )" << AMARILLO << "|  |" << BLANCO   << R"(                ___/ /              )" << AMARILLO << "|" << RESET << '\n';
    cout << AMARILLO << "                     |" << ROJO     << R"(                 +-------+          )" << AMARILLO << "|  |" << BLANCO   << R"(               / ___/____           )" << AMARILLO << "|" << RESET << '\n';
    cout << AMARILLO << "                     |" << ROJO     << R"(                  | | | |           )" << AMARILLO << "|  |" << BLANCO   << R"(              <__________|          )" << AMARILLO << "|" << RESET << '\n';
    cout << AMARILLO << "                     |" << ROJO     << R"(                  | | | |           )" << AMARILLO << "|  |" << BLANCO   << R"(               \___ \               )" << AMARILLO << "|" << RESET << '\n';
    cout << AMARILLO << "                     |" << ROJO     << R"(                  `-----'           )" << AMARILLO << "|  |" << BLANCO   << R"(                   \_\              )" << AMARILLO << "|" << RESET << '\n';
    cout << AMARILLO << "                     +------------------------------------+  +------------------------------------+" << RESET << '\n';
    pie(AMARILLO, "Escoge una opcion:");
}

void compras(){
    cabecera(AZUL);

    cout << AZUL << "                                                     <  COMPRAS  >" << RESET << '\n';
    cout << '\n';
    cout << AZUL << " +------------------------------------+  +------------------------------------+  +------------------------------------+" << RESET << '\n';
    cout << AZUL     << " |" << AZUL     << R"(        1. Registrar compra         )" << AZUL     << "|  |" << CIAN     << R"(      2. Historial de compras       )" << AZUL     << "|  |" << ROJO     << R"(             0. Volver              )" << AZUL     << "|" << RESET << '\n';
    cout << AZUL     << " |" << AZUL     << R"(          __         .---.          )" << AZUL     << "|  |" << CIAN     << R"(            .-----------.           )" << AZUL     << "|  |" << ROJO     << R"(                    __              )" << AZUL     << "|" << RESET << '\n';
    cout << AZUL     << " |" << AZUL     << R"(            \_______(  +  )         )" << AZUL     << "|  |" << CIAN     << R"(            |   $  ---  |           )" << AZUL     << "|  |" << ROJO     << R"(                ___/ /              )" << AZUL     << "|" << RESET << '\n';
    cout << AZUL     << " |" << AZUL     << R"(             |  |  | \---/          )" << AZUL     << "|  |" << CIAN     << R"(            | --------- |           )" << AZUL     << "|  |" << ROJO     << R"(               / ___/____           )" << AZUL     << "|" << RESET << '\n';
    cout << AZUL     << " |" << AZUL     << R"(             |__|__|___/            )" << AZUL     << "|  |" << CIAN     << R"(            | --------- | .---.     )" << AZUL     << "|  |" << ROJO     << R"(              <__________|          )" << AZUL     << "|" << RESET << '\n';
    cout << AZUL     << " |" << AZUL     << R"(                /_____/             )" << AZUL     << "|  |" << CIAN     << R"(            | ---      |(  |_ )     )" << AZUL     << "|  |" << ROJO     << R"(               \___ \               )" << AZUL     << "|" << RESET << '\n';
    cout << AZUL     << " |" << AZUL     << R"(                O     O             )" << AZUL     << "|  |" << CIAN     << R"(            `v-v-v-v-v-' `---'      )" << AZUL     << "|  |" << ROJO     << R"(                   \_\              )" << AZUL     << "|" << RESET << '\n';
    cout << AZUL << " +------------------------------------+  +------------------------------------+  +------------------------------------+" << RESET << '\n';
    cout << "\n\n\n\n\n\n\n\n\n";
    pie(AZUL, "Escoge una opcion:");
}

void inventario(){
    cabecera(VERDE);

    cout << VERDE << "                                                    <  INVENTARIO  >" << RESET << '\n';
    cout << '\n';
    cout << VERDE << " +------------------------------------+  +------------------------------------+  +------------------------------------+" << RESET << '\n';
    cout << VERDE    << " |" << VERDE    << R"(      1. Ver productos y stock      )" << VERDE    << "|  |" << AMARILLO << R"(          2. Stock critico          )" << VERDE    << "|  |" << ROJO     << R"(       3. Productos vencidos        )" << VERDE    << "|" << RESET << '\n';
    cout << VERDE    << " |" << VERDE    << R"(               ______               )" << VERDE    << "|  |" << AMARILLO << R"(                    /\              )" << VERDE    << "|  |" << ROJO     << R"(                .------.            )" << VERDE    << "|" << RESET << '\n';
    cout << VERDE    << " |" << VERDE    << R"(              /_____/|              )" << VERDE    << "|  |" << AMARILLO << R"(                   /  \             )" << VERDE    << "|  |" << ROJO     << R"(               /  12    \           )" << VERDE    << "|" << RESET << '\n';
    cout << VERDE    << " |" << VERDE    << R"(             |__[]_|/    +---+      )" << VERDE    << "|  |" << AMARILLO << R"(                  / !! \            )" << VERDE    << "|  |" << ROJO     << R"(              |9   |    3|          )" << VERDE    << "|" << RESET << '\n';
    cout << VERDE    << " |" << VERDE    << R"(           ______ ______ | v |      )" << VERDE    << "|  |" << AMARILLO << R"(                 /  !!  \           )" << VERDE    << "|  |" << ROJO     << R"(              |    +--   |          )" << VERDE    << "|" << RESET << '\n';
    cout << VERDE    << " |" << VERDE    << R"(          /_____/|_____/|| v |      )" << VERDE    << "|  |" << AMARILLO << R"(                /   ..   \          )" << VERDE    << "|  |" << ROJO     << R"(               \    6   /           )" << VERDE    << "|" << RESET << '\n';
    cout << VERDE    << " |" << VERDE    << R"(         |__[]_|/|__[]_|/+---+      )" << VERDE    << "|  |" << AMARILLO << R"(                `--------'          )" << VERDE    << "|  |" << ROJO     << R"(                `------'            )" << VERDE    << "|" << RESET << '\n';
    cout << VERDE << " +------------------------------------+  +------------------------------------+  +------------------------------------+" << RESET << '\n';
    cout << VERDE << "                                         +------------------------------------+" << RESET << '\n';
    cout << VERDE    << "                                         |" << BLANCO   << R"(             0. Volver              )" << VERDE    << "|" << RESET << '\n';
    cout << VERDE    << "                                         |" << BLANCO   << R"(                    __              )" << VERDE    << "|" << RESET << '\n';
    cout << VERDE    << "                                         |" << BLANCO   << R"(                ___/ /              )" << VERDE    << "|" << RESET << '\n';
    cout << VERDE    << "                                         |" << BLANCO   << R"(               / ___/____           )" << VERDE    << "|" << RESET << '\n';
    cout << VERDE    << "                                         |" << BLANCO   << R"(              <__________|          )" << VERDE    << "|" << RESET << '\n';
    cout << VERDE    << "                                         |" << BLANCO   << R"(               \___ \               )" << VERDE    << "|" << RESET << '\n';
    cout << VERDE    << "                                         |" << BLANCO   << R"(                   \_\              )" << VERDE    << "|" << RESET << '\n';
    cout << VERDE << "                                         +------------------------------------+" << RESET << '\n';
    pie(VERDE, "Escoge una opcion:");
}

void busqueda(){
    cabecera(MAGENTA);

    cout << MAGENTA << "                                                 <  BUSCAR Y ORDENAR  >" << RESET << '\n';
    cout << '\n';
    cout << MAGENTA << " +------------------------------------+  +------------------------------------+  +------------------------------------+" << RESET << '\n';
    cout << MAGENTA  << " |" << CIAN     << R"(        1. Buscar por codigo        )" << MAGENTA  << "|  |" << AZUL     << R"(        2. Buscar por nombre        )" << MAGENTA  << "|  |" << AMARILLO << R"(       3. Ordenar por precio        )" << MAGENTA  << "|" << RESET << '\n';
    cout << MAGENTA  << " |" << CIAN     << R"(        .---. .---.                 )" << MAGENTA  << "|  |" << AZUL     << R"(        .---. .---.                 )" << MAGENTA  << "|  |" << AMARILLO << R"(                   ______           )" << MAGENTA  << "|" << RESET << '\n';
    cout << MAGENTA  << " |" << CIAN     << R"(        |---| |---|   .----.        )" << MAGENTA  << "|  |" << AZUL     << R"(        |---| |---|   .----.        )" << MAGENTA  << "|  |" << AMARILLO << R"(                  / $   /|          )" << MAGENTA  << "|" << RESET << '\n';
    cout << MAGENTA  << " |" << CIAN     << R"(        |   | |   |  /      \       )" << MAGENTA  << "|  |" << AZUL     << R"(        |   | |   |  /      \       )" << MAGENTA  << "|  |" << AMARILLO << R"(                 /_____/ |          )" << MAGENTA  << "|" << RESET << '\n';
    cout << MAGENTA  << " |" << CIAN     << R"(        |---| |---| |        |      )" << MAGENTA  << "|  |" << AZUL     << R"(        |---| |---| |        |      )" << MAGENTA  << "|  |" << AMARILLO << R"(                 | S/  | /          )" << MAGENTA  << "|" << RESET << '\n';
    cout << MAGENTA  << " |" << CIAN     << R"(        |___| |___|  \______/       )" << MAGENTA  << "|  |" << AZUL     << R"(        |___| |___|  \______/       )" << MAGENTA  << "|  |" << AMARILLO << R"(                 |_____|/           )" << MAGENTA  << "|" << RESET << '\n';
    cout << MAGENTA  << " |" << CIAN     << R"(                           \_\      )" << MAGENTA  << "|  |" << AZUL     << R"(                           \_\      )" << MAGENTA  << "|  |" << AMARILLO << R"(                  =====             )" << MAGENTA  << "|" << RESET << '\n';
    cout << MAGENTA << " +------------------------------------+  +------------------------------------+  +------------------------------------+" << RESET << '\n';
    cout << MAGENTA << " +------------------------------------+  +------------------------------------+  +------------------------------------+" << RESET << '\n';
    cout << MAGENTA  << " |" << VERDE    << R"(        4. Ordenar por stock        )" << MAGENTA  << "|  |" << MAGENTA  << R"(       5. Ordenar por nombre        )" << MAGENTA  << "|  |" << ROJO     << R"(             0. Volver              )" << MAGENTA  << "|" << RESET << '\n';
    cout << MAGENTA  << " |" << VERDE    << R"(               ______               )" << MAGENTA  << "|  |" << MAGENTA  << R"(               A  ^   1  v          )" << MAGENTA  << "|  |" << ROJO     << R"(                    __              )" << MAGENTA  << "|" << RESET << '\n';
    cout << MAGENTA  << " |" << VERDE    << R"(              /_____/|              )" << MAGENTA  << "|  |" << MAGENTA  << R"(               B  |   2  |          )" << MAGENTA  << "|  |" << ROJO     << R"(                ___/ /              )" << MAGENTA  << "|" << RESET << '\n';
    cout << MAGENTA  << " |" << VERDE    << R"(             |__[]_|/    +---+      )" << MAGENTA  << "|  |" << MAGENTA  << R"(               C  |   3  |          )" << MAGENTA  << "|  |" << ROJO     << R"(               / ___/____           )" << MAGENTA  << "|" << RESET << '\n';
    cout << MAGENTA  << " |" << VERDE    << R"(           ______ ______ | v |      )" << MAGENTA  << "|  |" << MAGENTA  << R"(               D  |   4  |          )" << MAGENTA  << "|  |" << ROJO     << R"(              <__________|          )" << MAGENTA  << "|" << RESET << '\n';
    cout << MAGENTA  << " |" << VERDE    << R"(          /_____/|_____/|| v |      )" << MAGENTA  << "|  |" << MAGENTA  << R"(               E  |   5  |          )" << MAGENTA  << "|  |" << ROJO     << R"(               \___ \               )" << MAGENTA  << "|" << RESET << '\n';
    cout << MAGENTA  << " |" << VERDE    << R"(         |__[]_|/|__[]_|/+---+      )" << MAGENTA  << "|  |" << MAGENTA  << R"(                  |      |          )" << MAGENTA  << "|  |" << ROJO     << R"(                   \_\              )" << MAGENTA  << "|" << RESET << '\n';
    cout << MAGENTA << " +------------------------------------+  +------------------------------------+  +------------------------------------+" << RESET << '\n';
    pie(MAGENTA, "Escoge una opcion:");
}

void nuevaVenta(){
    cabecera(CIAN);
    cout << CIAN << "                                               <  MODULO: NUEVA VENTA  >" << RESET << '\n';
    cout << '\n';
}

void historialVentas(){
    cabecera(ROJO);
    cout << ROJO << "                                               <  HISTORIAL DE VENTAS  >" << RESET << '\n';
    cout << '\n';
}

void reportes(){
    cabecera(BLANCO);
    cout << BLANCO << "                                                 <  REPORTE GENERAL  >" << RESET << '\n';
    cout << '\n';
}

}
