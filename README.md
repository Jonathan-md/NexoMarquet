# 🛒 NexoMarket — Sistema de Gestión de Ventas e Inventario

Aplicación de consola desarrollada en **C++ orientado a objetos (C++17)** para automatizar e interconectar los procesos de gestión de ventas, compras y control de inventario de un minimarket, garantizando la persistencia íntegra de los registros mediante archivos de texto secuenciales (`.txt`).

---

## 👥 Integrantes del Equipo

| Nombre completo | Código | Rol / Módulo principal | Usuario GitHub |
| :--- | :---: | :--- | :---: |
| **Jonathan Daniel Perca Mamani** | `2025-119031` | Productos, inventario, POO y UML | [@Jonathan-md](https://github.com/Jonathan-md) |
| **Natalia Lizeth Huanca Quispe** | `2025-119011` | Persistencia en TXT, algoritmos y reportes | [@nhuancaq](https://github.com/nhuancaq) |
| **Rene David Charaña Jalire** | `2025-119017` | Ventas, carrito, consola e integración | [@Rene2145](https://github.com/Rene2145) |

---

## 📄 Enlaces del Proyecto (Informe y Presentación)

* **Informe colaborativo en Google Docs:** [Proyecto II Unidad_PA - Informe Final](https://docs.google.com/document/d/1U0dncI57Y7mkMttU5mGJSCMBdig07tkz2MRLpSYIncM/edit?tab=t.0)
* **Presentación ejecutiva en Canva:** [Ver diapositivas del proyecto](https://canva.link/4b8udt2g0ezkybx)

---

## 🎯 Problema Abordado y Solución Implementada

### Problema
En establecimientos comerciales de tipo minimarket que operan sin herramientas automatizadas integradas, el registro manual o independiente de ventas e inventario genera desfases críticos entre las existencias físicas y los registros contables. Esta desconexión impide detectar oportunamente niveles críticos de reposición, dificulta la trazabilidad histórica de precios y expone al negocio a pérdidas económicas por la comercialización inadvertida de productos perecederos vencidos o quiebres de stock durante la atención al cliente.

### Solución Implementada
**NexoMarket** proporciona un sistema determinista y de bajo consumo de recursos que integra los principios de la Programación Orientada a Objetos (encapsulamiento, herencia, polimorfismo, clases abstractas, composición/asociación y sobrecarga de operadores) para:
* Sincronizar cada venta confirmada con la deducción automática de existencias.
* Validar fechas de vencimiento mediante **polimorfismo** (`ProductoPerecedero` vs. `ProductoNoPerecedero`) para bloquear la venta de artículos caducados.
* Conservar la trazabilidad de precios históricos en los comprobantes de venta.
* Emitir reportes de auditoría y alertas de stock crítico en archivos `.txt`.

---

## ⚙️ Principales Funcionalidades

El sistema cuenta con un menú interactivo en consola que permite ejecutar las operaciones completas de gestión:

1. **Registro de elementos:** Alta de nuevos productos (perecederos y no perecederos), clientes y registro de ventas con validación de duplicados y datos de entrada.
2. **Consulta y listado:** Visualización tabular del catálogo completo, detalle de existencias y movimientos históricos.
3. **Búsqueda por criterios:** Localización rápida de productos por código/ID, nombre o categoría.
4. **Modificación y eliminación:** Actualización de precios, reposición de stock y baja lógica o física de registros.
5. **Ordenamiento de registros:** Clasificación dinámica del inventario por precio, cantidad en stock o nombre.
6. **Persistencia en archivos secuenciales (`.txt`):** Guardado automático y recuperación íntegra de los datos al iniciar y cerrar el programa sin pérdida de información.
7. **Generación de reportes (`.txt`):** Exportación de reportes de ventas realizadas y alertas de productos con stock crítico en la carpeta `reportes/`.

---

## 📂 Estructura del Repositorio

```text
NexoMarquet/
├── data/               # Archivos secuenciales (.txt) con datos iniciales y persistencia
├── docs/               # Diagrama de clases UML, informe y diapositivas en PDF
├── reportes/           # Reportes generados por el sistema (.txt)
├── src/                # Código fuente modularizado en cabeceras (.h) e implementación (.cpp)
└── README.md           # Documentación general del proyecto