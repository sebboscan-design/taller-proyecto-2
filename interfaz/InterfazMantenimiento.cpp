#include "Interfaz.hpp"
#include "../mantenimiento/OperacionesMantenimiento.hpp"
#include <iostream>
#include <iomanip>

using namespace std;

void Interfaz::menuMantenimiento() {
    int opcion = -1;
    do {
        cout << "\n--- MANTENIMIENTO ---\n";
        cout << "1. Verificar integridad\n";
        cout << "2. Crear backup\n";
        cout << "0. Volver\n";
        opcion = leerOpcion("Seleccione una opcion", 0, 2);

        switch (opcion) {
            case 1: menuVerificarIntegridad(); break;
            case 2: menuCrearBackup(); break;
        }
    } while (opcion != 0 && opcion != -1);
}

void Interfaz::menuVerificarIntegridad() {
    ReporteIntegridad reporte;
    if (OperacionesMantenimiento::verificarIntegridad(reporte) != OK) {
        mostrarErrorArchivo();
        return;
    }

    cout << "\n";
    for (int i = 0; i < reporte.getMensajesGuardados(); i++) cout << reporte.getMensaje(i) << "\n";
    if (reporte.getProblemas() > MAX_PROBLEMAS) {
        cout << "(y " << reporte.getProblemas() - MAX_PROBLEMAS << " problema(s) mas)\n";
    }

    cout << "+-------------------------------------------------------+\n";
    cout << "|            REPORTE DE INTEGRIDAD DEL SISTEMA          |\n";
    cout << "+-------------------------------------------------------+\n";
    cout << "| Vehiculos verificados : " << left << setw(30) << reporte.getVehiculosVerificados() << "|\n";
    cout << "| Mecanicos verificados : " << setw(30) << reporte.getMecanicosVerificados() << "|\n";
    cout << "| Repuestos verificados : " << setw(30) << reporte.getRepuestosVerificados() << "|\n";
    cout << "| Ordenes verificadas   : " << setw(30) << reporte.getOrdenesVerificadas() << "|\n";
    cout << "|                                                       |\n";
    cout << "| Problemas encontrados : " << setw(30) << reporte.getProblemas() << "|\n";
    cout << "| Estado: " << setw(46)
         << (reporte.getProblemas() == 0 ? "SISTEMA INTEGRO" : "SE ENCONTRARON PROBLEMAS") << "|\n";
    cout << "+-------------------------------------------------------+\n";
}

void Interfaz::menuCrearBackup() {
    char ruta[80];
    if (OperacionesMantenimiento::crearBackup(ruta, 80) != OK) {
        mostrarErrorArchivo();
        return;
    }
    cout << "Backup creado en la carpeta: " << ruta << "\n";
}
