#include "Interfaz.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include "../vehiculos/OperacionesVehiculos.hpp"
#include "../utilidades/ListaResultados.hpp"
#include "../utilidades/Formatos.hpp"
#include <iostream>
#include <iomanip>

using namespace std;

void Interfaz::menuVehiculos() {
    int opcion = -1;
    do {
        cout << "\n--- MENU VEHICULOS ---\n";
        cout << "1. Registrar vehiculo\n";
        cout << "2. Buscar vehiculo\n";
        cout << "3. Actualizar vehiculo\n";
        cout << "4. Eliminar vehiculo\n";
        cout << "5. Listar vehiculos\n";
        cout << "0. Volver\n";
        opcion = leerOpcion("Seleccione una opcion", 0, 5);

        switch (opcion) {
            case 1: menuRegistrarVehiculo(); break;
            case 2: menuBuscarVehiculo(); break;
            case 3: menuActualizarVehiculo(); break;
            case 4: menuEliminarVehiculo(); break;
            case 5: menuListarVehiculos(); break;
        }
    } while (opcion != 0 && opcion != -1); // -1: se acabo la entrada
}

void Interfaz::menuRegistrarVehiculo() {
    cout << "\n--- REGISTRAR VEHICULO (Escriba CANCELAR para abortar) ---\n";

    // se leen en variables sueltas: los atributos de Vehiculo son privados
    char placa[Vehiculo::TAM_PLACA], marca[Vehiculo::TAM_MARCA], modelo[Vehiculo::TAM_MODELO];
    char propietario[Vehiculo::TAM_NOMBRE], cedula[Vehiculo::TAM_CEDULA], telefono[Vehiculo::TAM_TELEFONO];
    int anio = 0, kilometraje = 0;
    if (!leerTexto("Placa: ", placa, Vehiculo::TAM_PLACA)) return;
    if (!leerTexto("Marca: ", marca, Vehiculo::TAM_MARCA)) return;
    if (!leerTexto("Modelo: ", modelo, Vehiculo::TAM_MODELO)) return;
    if (!leerEntero("Anio: ", anio)) return;
    if (!leerEntero("Kilometraje: ", kilometraje)) return;
    if (!leerTexto("Propietario: ", propietario, Vehiculo::TAM_NOMBRE)) return;
    if (!leerTexto("Cedula del propietario: ", cedula, Vehiculo::TAM_CEDULA)) return;
    if (!leerTexto("Telefono del propietario: ", telefono, Vehiculo::TAM_TELEFONO)) return;

    if (!confirmar("Desea guardar este vehiculo? (S/N): ")) {
        cout << "Registro cancelado.\n";
        return;
    }

    Vehiculo datos(placa, marca, modelo, anio, kilometraje, propietario, cedula, telefono);
    int idNuevo = 0;
    Resultado res = OperacionesVehiculos::registrar(datos, idNuevo);
    if (res == OK) {
        cout << "Vehiculo " << datos.getPlaca() << " registrado con ID " << idNuevo << ".\n";
    } else if (res == ERROR_DUPLICADO) {
        cout << "ERROR: La placa '" << datos.getPlaca() << "' ya esta registrada.\n";
    } else if (res == ERROR_DATO_INVALIDO) {
        cout << "ERROR: Datos no validos. Revise: placa de 6-7 letras/numeros, anio entre "
             << Vehiculo::ANIO_MINIMO << " y " << Vehiculo::ANIO_MAXIMO << ", "
             << "kilometraje >= 0, cedula valida y campos no vacios.\n";
    } else {
        mostrarErrorArchivo();
    }
}

void Interfaz::menuBuscarVehiculo() {
    cout << "\n--- BUSCAR VEHICULO ---\n";
    cout << "1. Por ID\n";
    cout << "2. Por placa exacta\n";
    cout << "3. Por propietario (parcial)\n";
    int op = leerOpcion("Seleccione opcion", 1, 3);

    if (op == 1) {
        int id;
        if (!leerEntero("ID del vehiculo: ", id)) return;

        Vehiculo v;
        Resultado res = OperacionesVehiculos::obtenerPorId(id, v);
        if (res == OK || res == ERROR_ELIMINADO) {
            // mensaje de depuracion: se leyo por calculo, sin recorrer
            cout << "[DEPURACION] Vehiculo ID " << id << " leido en el byte "
                 << OperacionesVehiculos::posicionEnArchivo(id) << " de datos/vehiculos.bin ("
                 << OperacionesVehiculos::tamanoHeader() << " + (" << id << " - 1) x "
                 << Vehiculo::tamano() << ")\n";
        }
        if (res == OK) {
            mostrarVehiculo(v);
        } else if (res == ERROR_ELIMINADO) {
            cout << "El vehiculo ID " << id << " (" << v.getPlaca() << ") fue ELIMINADO.\n";
        } else if (res == ERROR_NO_EXISTE) {
            cout << "No existe un vehiculo con ID " << id << ".\n";
        } else {
            mostrarErrorArchivo();
        }
    } else if (op == 2) {
        char placa[Vehiculo::TAM_PLACA];
        if (!leerTexto("Placa: ", placa, Vehiculo::TAM_PLACA)) return;
        Formatos::convertirAMayusculas(placa);

        Vehiculo v;
        Resultado res = OperacionesVehiculos::obtenerPorPlaca(placa, v);
        if (res == OK) {
            mostrarVehiculo(v);
        } else if (res == ERROR_NO_EXISTE) {
            cout << "No hay un vehiculo activo con la placa '" << placa << "'.\n";
        } else {
            mostrarErrorArchivo();
        }
    } else if (op == 3) {
        char texto[100];
        if (!leerTexto("Nombre o parte del propietario: ", texto, 100)) return;

        ListaResultados<Vehiculo> lista;
        Resultado res = OperacionesVehiculos::buscarPorPropietario(texto, lista);
        if (res != OK) {
            mostrarErrorArchivo();
            return;
        }
        if (lista.getCantidad() == 0) {
            cout << "Ningun propietario contiene '" << texto << "'.\n";
            return;
        }
        for (int i = 0; i < lista.getCantidad(); i++) mostrarVehiculo(lista.obtener(i));
        avisarSiHayMas(lista.hayMas(), lista.getCantidad());
    }
}

void Interfaz::menuActualizarVehiculo() {
    cout << "\n--- ACTUALIZAR VEHICULO ---\n";
    char placa[Vehiculo::TAM_PLACA];
    if (!leerTexto("Placa del vehiculo: ", placa, Vehiculo::TAM_PLACA)) return;
    Formatos::convertirAMayusculas(placa);

    Vehiculo actual;
    Resultado busqueda = OperacionesVehiculos::obtenerPorPlaca(placa, actual);
    if (busqueda == ERROR_NO_EXISTE) {
        cout << "No hay un vehiculo activo con la placa '" << placa << "'.\n";
        return;
    }
    if (busqueda != OK) {
        mostrarErrorArchivo();
        return;
    }
    mostrarVehiculo(actual);

    cout << "Ingrese los datos nuevos (la placa y el kilometraje no se cambian aqui):\n";
    char marca[Vehiculo::TAM_MARCA], modelo[Vehiculo::TAM_MODELO];
    char propietario[Vehiculo::TAM_NOMBRE], cedula[Vehiculo::TAM_CEDULA], telefono[Vehiculo::TAM_TELEFONO];
    int anio = 0;
    if (!leerTexto("Marca: ", marca, Vehiculo::TAM_MARCA)) return;
    if (!leerTexto("Modelo: ", modelo, Vehiculo::TAM_MODELO)) return;
    if (!leerEntero("Anio: ", anio)) return;
    if (!leerTexto("Propietario: ", propietario, Vehiculo::TAM_NOMBRE)) return;
    if (!leerTexto("Cedula del propietario: ", cedula, Vehiculo::TAM_CEDULA)) return;
    if (!leerTexto("Telefono del propietario: ", telefono, Vehiculo::TAM_TELEFONO)) return;

    if (!confirmar("Desea guardar los cambios? (S/N): ")) {
        cout << "Actualizacion cancelada.\n";
        return;
    }

    Resultado res = OperacionesVehiculos::actualizar(actual.getId(), marca, modelo, anio,
                                                     propietario, cedula, telefono);
    if (res == OK) {
        cout << "Vehiculo " << actual.getPlaca() << " actualizado.\n";
    } else if (res == ERROR_DATO_INVALIDO) {
        cout << "ERROR: Datos no validos (anio entre " << Vehiculo::ANIO_MINIMO << " y "
             << Vehiculo::ANIO_MAXIMO << ", cedula valida, campos no vacios).\n";
    } else {
        mostrarErrorArchivo();
    }
}

void Interfaz::menuEliminarVehiculo() {
    cout << "\n--- ELIMINAR VEHICULO ---\n";
    char placa[Vehiculo::TAM_PLACA];
    if (!leerTexto("Placa del vehiculo: ", placa, Vehiculo::TAM_PLACA)) return;
    Formatos::convertirAMayusculas(placa);

    Vehiculo actual;
    Resultado busqueda = OperacionesVehiculos::obtenerPorPlaca(placa, actual);
    if (busqueda == ERROR_NO_EXISTE) {
        cout << "No hay un vehiculo activo con la placa '" << placa << "'.\n";
        return;
    }
    if (busqueda != OK) {
        mostrarErrorArchivo();
        return;
    }
    mostrarVehiculo(actual);

    if (!confirmar("Seguro que desea eliminar este vehiculo? (S/N): ")) {
        cout << "Eliminacion cancelada.\n";
        return;
    }

    int ordenes = 0;
    Resultado res = OperacionesVehiculos::eliminar(actual.getId(), ordenes);
    if (res == OK) {
        cout << "Vehiculo " << actual.getPlaca() << " eliminado.\n";
    } else if (res == ERROR_TIENE_ORDENES) {
        cout << "ERROR: El vehiculo '" << actual.getPlaca() << "' tiene " << ordenes
             << " orden(es) registrada(s) y no puede eliminarse.\n";
    } else {
        mostrarErrorArchivo();
    }
}

void Interfaz::menuListarVehiculos() {
    ListaResultados<Vehiculo> lista;
    if (OperacionesVehiculos::listar(lista) != OK) {
        mostrarErrorArchivo();
        return;
    }
    if (lista.getCantidad() == 0) {
        cout << "No hay vehiculos registrados.\n";
        return;
    }

    cout << "\n" << left << setw(5) << "ID" << setw(10) << "PLACA" << setw(14) << "MARCA"
         << setw(14) << "MODELO" << setw(6) << "ANIO" << setw(10) << "KM" << "PROPIETARIO\n";
    cout << Formatos::lineaSeparadora(78, '-') << "\n";
    for (int i = 0; i < lista.getCantidad(); i++) {
        const Vehiculo& v = lista.obtener(i);
        cout << left << setw(5) << v.getId() << setw(10) << v.getPlaca() << setw(14) << v.getMarca()
             << setw(14) << v.getModelo() << setw(6) << v.getAnio() << setw(10) << v.getKilometraje()
             << v.getNombrePropietario() << "\n";
    }
    cout << "Total de vehiculos: " << lista.getCantidad() << "\n";
    avisarSiHayMas(lista.hayMas(), lista.getCantidad());
}

void Interfaz::mostrarVehiculo(const Vehiculo& v) {
    cout << "----------------------------------------\n";
    cout << "ID " << v.getId() << " | " << v.getPlaca() << " | " << v.getMarca() << " " << v.getModelo()
         << " " << v.getAnio() << " | " << v.getKilometraje() << " km\n";
    cout << "Propietario: " << v.getNombrePropietario() << " (" << v.getCedulaPropietario()
         << ", tel. " << v.getTelefonoPropietario() << ")\n";
}
