#include "Interfaz.hpp"
#include "../taller/OperacionesTaller.hpp"
#include <iostream>

using namespace std;

Interfaz::Interfaz() : taller() {}

int Interfaz::ejecutar(Resultado inicio) {
    // main ya intento crear datos/ y los .bin que faltaban
    if (inicio != OK) {
        mostrarErrorArchivo();
        return 1;
    }
    if (!OperacionesTaller::tallerRegistrado()) {
        if (!pedirDatosTaller()) return 1;
    }
    if (OperacionesTaller::obtener(taller) != OK) {
        mostrarErrorArchivo();
        return 1;
    }

    menuPrincipal();
    return 0;
}

// Primera vez que se corre: pide los datos del taller y crea taller.bin
bool Interfaz::pedirDatosTaller() {
    cout << "Primer arranque: ingrese los datos del taller.\n";
    char nombre[Taller::TAM_NOMBRE], rif[Taller::TAM_RIF];
    char direccion[Taller::TAM_DIRECCION], telefono[Taller::TAM_TELEFONO];
    if (!leerTexto("Nombre del taller: ", nombre, Taller::TAM_NOMBRE)) return false;
    if (!leerTexto("RIF: ", rif, Taller::TAM_RIF)) return false;
    if (!leerTexto("Direccion: ", direccion, Taller::TAM_DIRECCION)) return false;
    if (!leerTexto("Telefono: ", telefono, Taller::TAM_TELEFONO)) return false;

    Resultado res = OperacionesTaller::registrar(Taller(nombre, rif, direccion, telefono));
    if (res == ERROR_DATO_INVALIDO) {
        cout << "ERROR: El nombre y el RIF del taller no pueden estar vacios.\n";
        return false;
    }
    if (res != OK) {
        mostrarErrorArchivo();
        return false;
    }
    cout << "Taller registrado.\n";
    return true;
}

void Interfaz::menuPrincipal() {
    int opcion = -1;
    do {
        cout << "\n+-------------------------------------------+\n";
        cout << "  SISTEMA DE GESTION DE TALLER\n";
        cout << "  Taller: " << taller.getNombre() << "\n";
        cout << "+-------------------------------------------+\n";
        cout << "1. Gestion de Vehiculos\n";
        cout << "2. Gestion de Mecanicos\n";
        cout << "3. Inventario de Repuestos\n";
        cout << "4. Ordenes de Servicio\n";
        cout << "5. Reportes\n";
        cout << "6. Mantenimiento\n";
        cout << "0. Salir\n";
        opcion = leerOpcion("Seleccione una opcion", 0, 6);

        switch (opcion) {
            case 1: menuVehiculos(); break;
            case 2: menuMecanicos(); break;
            case 3: menuRepuestos(); break;
            case 4: menuOrdenes(); break;
            case 5: menuReportes(); break;
            case 6: menuMantenimiento(); break;
            case 0:
                // los datos ya estan en disco, pero igual se confirma.
                // 7 no es una opcion: solo sirve para que el do-while no termine
                if (!confirmar("Desea salir del programa? (S/N): ")) opcion = 7;
                break;
        }
    } while (opcion != 0 && opcion != -1); // -1: se acabo la entrada
    cout << "Hasta luego.\n";
}
