#include "Interfaz.hpp"
#include "../taller/OperacionesTaller.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include "../vehiculos/OperacionesVehiculos.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../mecanicos/OperacionesMecanicos.hpp"
#include <iostream>
#include <cstdio>

using namespace std;

void Interfaz::mostrarErrorArchivo() {
    cout << "ERROR: No se pudo acceder al archivo '" << OperacionesTaller::archivoConError()
         << "'. La operacion no se realizo.\n";
}

void Interfaz::avisarSiHayMas(bool hayMas, int mostrados) {
    if (hayMas) {
        cout << "(Hay mas resultados. Solo se muestran los primeros " << mostrados
             << "; use una busqueda mas especifica.)\n";
    }
}

// Los IDs nunca se muestran solos: siempre con algo que la persona reconozca
void Interfaz::describirVehiculo(int id, char* destino, int tamano) {
    Vehiculo v;
    Resultado lectura = OperacionesVehiculos::obtenerPorId(id, v);
    if (lectura == OK || lectura == ERROR_ELIMINADO) {
        snprintf(destino, tamano, "%s - %s %s", v.getPlaca(), v.getMarca(), v.getModelo());
    } else {
        snprintf(destino, tamano, "(vehiculo ID %d no encontrado)", id);
    }
}

void Interfaz::describirMecanico(int id, char* destino, int tamano) {
    Mecanico m;
    Resultado lectura = OperacionesMecanicos::obtenerPorId(id, m);
    if (lectura == OK) {
        snprintf(destino, tamano, "%s", m.getNombre());
    } else if (lectura == ERROR_ELIMINADO) {
        snprintf(destino, tamano, "%s (BAJA)", m.getNombre());
    } else {
        snprintf(destino, tamano, "(mecanico ID %d no encontrado)", id);
    }
}
