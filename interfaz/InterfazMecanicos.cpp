#include "Interfaz.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../mecanicos/OperacionesMecanicos.hpp"
#include "../ordenes/OperacionesOrdenes.hpp"
#include "../utilidades/ListaResultados.hpp"
#include "../utilidades/Formatos.hpp"
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

void Interfaz::menuMecanicos() {
    int opcion = -1;
    do {
        cout << "\n--- MENU MECANICOS ---\n";
        cout << "1. Registrar mecanico\n";
        cout << "2. Buscar mecanico por ID\n";
        cout << "3. Listar mecanicos\n";
        cout << "4. Dar de baja mecanico\n";
        cout << "0. Volver\n";
        opcion = leerOpcion("Seleccione una opcion", 0, 4);

        switch (opcion) {
            case 1: menuRegistrarMecanico(); break;
            case 2: menuBuscarMecanico(); break;
            case 3: menuListarMecanicos(); break;
            case 4: menuDarDeBajaMecanico(); break;
        }
    } while (opcion != 0 && opcion != -1);
}

void Interfaz::menuRegistrarMecanico() {
    cout << "\n--- REGISTRAR MECANICO (Escriba CANCELAR para abortar) ---\n";

    char nombre[Mecanico::TAM_NOMBRE], cedula[Mecanico::TAM_CEDULA];
    char especialidad[Mecanico::TAM_ESPECIALIDAD], fechaIngreso[Mecanico::TAM_FECHA];
    if (!leerTexto("Nombre: ", nombre, Mecanico::TAM_NOMBRE)) return;
    if (!leerTexto("Cedula: ", cedula, Mecanico::TAM_CEDULA)) return;
    if (!leerTexto("Especialidad (MOTOR, FRENOS, ELECTRICIDAD, SUSPENSION, GENERAL): ",
                   especialidad, Mecanico::TAM_ESPECIALIDAD)) return;
    if (!leerTexto("Fecha de ingreso (AAAA-MM-DD): ", fechaIngreso, Mecanico::TAM_FECHA)) return;

    if (!confirmar("Desea guardar este mecanico? (S/N): ")) {
        cout << "Registro cancelado.\n";
        return;
    }

    Mecanico datos(nombre, cedula, especialidad, fechaIngreso);
    int idNuevo = 0;
    Resultado res = OperacionesMecanicos::registrar(datos, idNuevo);
    if (res == OK) {
        cout << "Mecanico '" << datos.getNombre() << "' registrado con ID " << idNuevo << ".\n";
    } else if (res == ERROR_DUPLICADO) {
        cout << "ERROR: La cedula '" << datos.getCedula() << "' ya esta registrada.\n";
    } else if (res == ERROR_DATO_INVALIDO) {
        cout << "ERROR: Datos no validos. Revise: nombre no vacio, cedula valida, especialidad permitida "
             << "y fecha AAAA-MM-DD.\n";
    } else {
        mostrarErrorArchivo();
    }
}

void Interfaz::menuBuscarMecanico() {
    int id;
    if (!leerEntero("ID del mecanico: ", id)) return;

    Mecanico m;
    Resultado res = OperacionesMecanicos::obtenerPorId(id, m);
    if (res == OK || res == ERROR_ELIMINADO) {
        cout << "----------------------------------------\n";
        cout << "ID " << m.getId() << " | " << m.getNombre() << " | " << m.getCedula() << " | "
             << m.getEspecialidad() << " | Ingreso: " << m.getFechaIngreso() << "\n";
        cout << "Estado: " << (res == OK ? "ACTIVO" : "DADO DE BAJA") << "\n";
        int abiertas = OperacionesOrdenes::contarAbiertasDeMecanico(id);
        if (abiertas >= 0) cout << "Ordenes abiertas: " << abiertas << "\n";
    } else if (res == ERROR_NO_EXISTE) {
        cout << "No existe un mecanico con ID " << id << ".\n";
    } else {
        mostrarErrorArchivo();
    }
}

void Interfaz::menuListarMecanicos() {
    ListaResultados<FilaMecanico> lista;
    if (OperacionesMecanicos::listar(lista) != OK) {
        mostrarErrorArchivo();
        return;
    }
    if (lista.getCantidad() == 0) {
        cout << "No hay mecanicos registrados.\n";
        return;
    }

    cout << "\n" << left << setw(5) << "ID" << setw(24) << "NOMBRE" << setw(14) << "CEDULA"
         << setw(14) << "ESPECIALIDAD" << setw(10) << "ESTADO" << "ABIERTAS\n";
    cout << Formatos::lineaSeparadora(75, '-') << "\n";
    for (int i = 0; i < lista.getCantidad(); i++) {
        const Mecanico& m = lista.obtener(i).mecanico;
        cout << left << setw(5) << m.getId() << setw(24) << m.getNombre() << setw(14) << m.getCedula()
             << setw(14) << m.getEspecialidad() << setw(10) << (m.estaEliminado() ? "BAJA" : "ACTIVO")
             << lista.obtener(i).ordenesAbiertas << "\n";
    }
    cout << "Total de mecanicos: " << lista.getCantidad() << "\n";
    avisarSiHayMas(lista.hayMas(), lista.getCantidad());
}

void Interfaz::menuDarDeBajaMecanico() {
    cout << "\n--- DAR DE BAJA MECANICO ---\n";
    int id;
    if (!leerEntero("ID del mecanico: ", id)) return;

    Mecanico m;
    Resultado busqueda = OperacionesMecanicos::obtenerPorId(id, m);
    if (busqueda == ERROR_NO_EXISTE) {
        cout << "No existe un mecanico con ID " << id << ".\n";
        return;
    }
    if (busqueda == ERROR_ELIMINADO) {
        cout << "El mecanico '" << m.getNombre() << "' ya estaba dado de baja.\n";
        return;
    }
    if (busqueda != OK) {
        mostrarErrorArchivo();
        return;
    }

    string pregunta = "Seguro que desea dar de baja a '" + string(m.getNombre()) + "'? (S/N): ";
    if (!confirmar(pregunta.c_str())) {
        cout << "Operacion cancelada.\n";
        return;
    }

    int abiertas = 0;
    Resultado res = OperacionesMecanicos::darDeBaja(id, abiertas);
    if (res == OK) {
        cout << "Mecanico '" << m.getNombre()
             << "' dado de baja. Sus ordenes cerradas y anuladas siguen en el historial.\n";
    } else if (res == ERROR_TIENE_ORDENES) {
        cout << "ERROR: El mecanico '" << m.getNombre() << "' tiene " << abiertas
             << " orden(es) ABIERTA(S) y no puede darse de baja.\n";
    } else {
        mostrarErrorArchivo();
    }
}
