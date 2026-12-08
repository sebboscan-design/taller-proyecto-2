// Caso de Uso 1 a nivel de persistencia: lee los .bin del Proyecto 2 con las
// clases nuevas y el GestorArchivos, sin pasar por la Interfaz ni las operaciones.
// Sirve para comprobar la compatibilidad binaria apenas existen las clases y el
// gestor (pasos 1 y 2 de la estrategia del enunciado), antes de tener los menus.
//
// Compilar (desde la carpeta del proyecto):
//   g++ -std=c++17 -Wall -Wextra pruebas/caso1_compatibilidad/verificar_lectura.cpp
//       vehiculos/Vehiculo.cpp mecanicos/Mecanico.cpp repuestos/Repuesto.cpp
//       ordenes/DetalleOrden.cpp ordenes/OrdenServicio.cpp persistencia/GestorArchivos.cpp
//       utilidades/Validaciones.cpp utilidades/Formatos.cpp -o verificar_lectura
// Correr:  ./verificar_lectura

#include "../../vehiculos/Vehiculo.hpp"
#include "../../mecanicos/Mecanico.hpp"
#include "../../repuestos/Repuesto.hpp"
#include "../../ordenes/OrdenServicio.hpp"
#include "../../persistencia/GestorArchivos.hpp"
#include "../../persistencia/Rutas.hpp"
#include <iostream>

using namespace std;

int main() {
    int vehiculos = 0, mecanicos = 0, repuestos = 0, ordenes = 0;

    cout << "Vehiculos (placa, anio, eliminado):\n";
    GestorArchivos::recorrer<Vehiculo>(RUTA_VEHICULOS, [&](const Vehiculo& v) {
        cout << "  " << v.getId() << " " << v.getPlaca() << " " << v.getAnio()
             << (v.estaEliminado() ? " ELIMINADO" : "") << "\n";
        vehiculos++;
        return true;
    });

    GestorArchivos::recorrer<Mecanico>(RUTA_MECANICOS, [&](const Mecanico&) { mecanicos++; return true; });
    GestorArchivos::recorrer<Repuesto>(RUTA_REPUESTOS, [&](const Repuesto&) { repuestos++; return true; });
    GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio&) { ordenes++; return true; });

    cout << "Registros leidos: " << vehiculos << " vehiculos, " << mecanicos << " mecanicos, "
         << repuestos << " repuestos, " << ordenes << " ordenes\n";

    // la orden #2 tiene 15 lineas: si el formato cambiara, aqui saldria basura
    OrdenServicio orden;
    if (GestorArchivos::leerPorId(RUTA_ORDENES, 2, orden) == ARCHIVO_OK) {
        cout << "Orden #2 (" << orden.getEstado() << "): " << orden.getNumLineas() << " lineas, total "
             << orden.calcularTotal() << "\n";
        for (int i = 0; i < orden.getNumLineas(); i++) {
            DetalleOrden linea = orden.getLinea(i);
            cout << "  repuesto " << linea.getIdRepuesto() << " x" << linea.getCantidad()
                 << " a " << linea.getPrecioUnitario() << "\n";
        }
    }
    cout << "Posicion calculada del vehiculo 5: byte " << GestorArchivos::posicion<Vehiculo>(5) << "\n";
    return 0;
}
