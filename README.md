# NexoMarket — Sistema de Gestión de Ventas e Inventario

Aplicación de consola desarrollada en **C++ orientado a objetos** para automatizar e interconectar los procesos de gestión de ventas, compras y control de inventario de un minimarket, garantizando la persistencia íntegra de los registros mediante archivos de texto secuenciales (`.txt`).

---

## 👥 Integrantes del Equipo

| Nombre completo | Código | Rol / Módulo principal | Usuario GitHub |
| :--- | :---: | :--- | :--- |
| **Jonathan Daniel Perca Mamani** | 2025-119031 | Productos, inventario, POO y UML | [@Jonathan-md](https://github.com/Jonathan-md) |
| **Natalia Lizeth Huanca Quispe** | 2025-119011 | Persistencia en TXT, algoritmos y reportes | [@nhuancaq](https://github.com/nhuancaq) |
| **Rene David Charaña Jalire** | 2025-119017 | Ventas, carrito, consola e integración | [@Rene2145](https://github.com/Rene2145) |

---

## 📄 Informe Colaborativo

* **Documento en Google Docs:** [Proyecto II Unidad_PA - Informe Final](https://docs.google.com/document/d/1U0dncI57Y7mkMttU5mGJSCMBdig07tkz2MRLpSYIncM/edit?tab=t.0) *(En elaboración)*

---

## 🎯 Problema Abordado y Solución

### Problema
En establecimientos comerciales de tipo minimarket que operan sin herramientas automatizadas integradas, el registro manual o independiente de ventas e inventario genera desfases críticos entre las existencias físicas y los registros contables. Esta desconexión impide detectar oportunamente niveles críticos de reposición, dificulta la trazabilidad histórica de precios y expone al negocio a pérdidas económicas por la comercialización inadvertida de productos perecederos vencidos o quiebres de stock durante la atención al cliente.

### Solución Implementada
**NexoMarket** proporciona un sistema determinista y de bajo consumo de recursos que sincroniza cada venta confirmada con la deducción automática de existencias, valida fechas de vencimiento mediante polimorfismo, conserva precios históricos y emite reportes de control en archivos `.txt`.

---

## 🛠️ Requisitos de Compilación y Ejecución

* **Lenguaje:** C++17 o superior.
* **Compilador recomendado:** `g++` (MinGW / UCRT64 en Windows o GCC en Linux/macOS).
* **Sistema Operativo:** Multiplataforma (consola/terminal).

---

## 🚀 Instrucciones para Compilar y Ejecutar

1. Clonar el repositorio y ubicarse en la carpeta raíz del proyecto:
   ```bash
   git clone [https://github.com/nhuancaq/NexoMarquet.git](https://github.com/nhuancaq/NexoMarquet.git)
   cd NexoMarquet