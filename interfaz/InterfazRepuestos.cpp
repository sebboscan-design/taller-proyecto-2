#include "Interfaz.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../repuestos/OperacionesRepuestos.hpp"
#include "../utilidades/ListaResultados.hpp"
#include "../utilidades/Formatos.hpp"
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

void Interfaz::menuRepuestos() {
    int opcion = -1;
    do {
        cout << "\n--- MENU REPUESTOS ---\n";
        cout << "1. Registrar repuesto\n";
        cout << "2. Buscar repuesto\n";
        cout << "3. Entrada de mercancia\n";
        cout << "4. Cambiar precio\n";
        cout << "5. Eliminar repuesto\n";
        cout << "6. Listar repuestos\n";
        cout << "0. Volver\n";
        opcion = leerOpcion("Seleccione una opcion", 0, 6);

        switch (opcion) {
            case 1: menuRegistrarRepuesto(); break;
            case 2: menuBuscarRepuesto(); break;
            case 3: menuEntradaMercancia(); break;
            case 4: menuCambiarPrecio(); break;
            case 5: menuEliminarRepuesto(); break;
            case 6: menuListarRepuestos(); break;
        }
    } while (opcion != 0 && opcion != -1);
}

// Busca un repuesto activo por codigo y avisa si no esta. true si lo encontro
bool Interfaz::pedirRepuestoPorCodigo(Repuesto& destino) {
    char codigo[Repuesto::TAM_CODIGO];
    if (!leerTexto("Codigo del repuesto: ", codigo, Repuesto::TAM_CODIGO)) return false;
    Formatos::convertirAMayusculas(codigo);

    Resultado res = OperacionesRepuestos::obtenerPorCodigo(codigo, destino);
    if (res == ERROR_NO_EXISTE) {
        cout << "No hay un repuesto activo con el codigo '" << codigo << "'.\n";
        return false;
    }
    if (res != OK) {
        mostrarErrorArchivo();
        return false;
    }
    return true;
}

void Interfaz::menuRegistrarRepuesto() {
    cout << "\n--- REGISTRAR REPUESTO (Escriba CANCELAR para abortar) ---\n";

    char codigo[Repuesto::TAM_CODIGO], nombre[Repuesto::TAM_NOMBRE], marca[Repuesto::TAM_MARCA];
    float precio = 0;
    int stock = 0, stockMinimo = 0;
    if (!leerTexto("Codigo: ", codigo, Repuesto::TAM_CODIGO)) return;
    if (!leerTexto("Nombre: ", nombre, Repuesto::TAM_NOMBRE)) return;
    if (!leerTexto("Marca: ", marca, Repuesto::TAM_MARCA)) return;
    if (!leerFlotante("Precio: ", precio)) return;
    if (!leerEntero("Stock: ", stock)) return;
    if (!leerEntero("Stock minimo: ", stockMinimo)) return;

    if (!confirmar("Desea guardar este repuesto? (S/N): ")) {
        cout << "Registro cancelado.\n";
        return;
    }

    Repuesto datos(codigo, nombre, marca, precio, stock, stockMinimo);
    int idNuevo = 0;
    Resultado res = OperacionesRepuestos::registrar(datos, idNuevo);
    if (res == OK) {
        cout << "Repuesto '" << datos.getNombre() << "' (" << datos.getCodigo() << ") registrado con ID "
             << idNuevo << ".\n";
    } else if (res == ERROR_DUPLICADO) {
        cout << "ERROR: El codigo '" << datos.getCodigo() << "' ya esta registrado.\n";
    } else if (res == ERROR_DATO_INVALIDO) {
        cout << "ERROR: Datos no validos. Revise: precio > 0, stock y stock minimo >= 0, campos no vacios.\n";
    } else {
        mostrarErrorArchivo();
    }
}

void Interfaz::menuBuscarRepuesto() {
    char texto[100];
    if (!leerTexto("Codigo o parte del nombre: ", texto, 100)) return;

    ListaResultados<Repuesto> lista;
    if (OperacionesRepuestos::buscar(texto, lista) != OK) {
        mostrarErrorArchivo();
        return;
    }
    if (lista.getCantidad() == 0) {
        cout << "Ningun repuesto coincide con '" << texto << "'.\n";
        return;
    }
    for (int i = 0; i < lista.getCantidad(); i++) mostrarRepuesto(lista.obtener(i));
    avisarSiHayMas(lista.hayMas(), lista.getCantidad());
}

void Interfaz::menuEntradaMercancia() {
    cout << "\n--- ENTRADA DE MERCANCIA ---\n";
    Repuesto r;
    if (!pedirRepuestoPorCodigo(r)) return;
    int cantidad;
    if (!leerEntero("Cantidad que llego: ", cantidad)) return;

    Resultado res = OperacionesRepuestos::registrarEntrada(r.getId(), cantidad);
    if (res == OK) {
        cout << "Entrada registrada. '" << r.getNombre() << "' ahora tiene " << r.getStock() + cantidad
             << " unidades.\n";
    } else if (res == ERROR_DATO_INVALIDO) {
        cout << "ERROR: La cantidad debe ser mayor a 0 (se ingreso " << cantidad << ").\n";
    } else {
        mostrarErrorArchivo();
    }
}

void Interfaz::menuCambiarPrecio() {
    cout << "\n--- CAMBIAR PRECIO ---\n";
    Repuesto r;
    if (!pedirRepuestoPorCodigo(r)) return;
    cout << "Precio actual de '" << r.getNombre() << "': " << fixed << setprecision(2) << r.getPrecio() << "\n";
    float nuevoPrecio;
    if (!leerFlotante("Nuevo precio: ", nuevoPrecio)) return;

    string pregunta = "Confirma el nuevo precio de '" + string(r.getNombre()) + "'? (S/N): ";
    if (!confirmar(pregunta.c_str())) {
        cout << "Cambio cancelado.\n";
        return;
    }

    Resultado res = OperacionesRepuestos::cambiarPrecio(r.getId(), nuevoPrecio);
    if (res == OK) {
        cout << "Precio de '" << r.getNombre() << "' actualizado a " << nuevoPrecio
             << ". Las ordenes ya registradas conservan su precio.\n";
    } else if (res == ERROR_DATO_INVALIDO) {
        cout << "ERROR: El precio debe ser mayor a 0 (se ingreso " << nuevoPrecio << ").\n";
    } else {
        mostrarErrorArchivo();
    }
}

void Interfaz::menuEliminarRepuesto() {
    cout << "\n--- ELIMINAR REPUESTO ---\n";
    Repuesto r;
    if (!pedirRepuestoPorCodigo(r)) return;
    mostrarRepuesto(r);

    if (!confirmar("Seguro que desea eliminar este repuesto? (S/N): ")) {
        cout << "Eliminacion cancelada.\n";
        return;
    }

    Resultado res = OperacionesRepuestos::eliminar(r.getId());
    if (res == OK) {
        cout << "Repuesto '" << r.getNombre() << "' eliminado.\n";
    } else if (res == ERROR_EN_USO) {
        cout << "ERROR: El repuesto '" << r.getNombre()
             << "' aparece en el detalle de alguna orden y no puede eliminarse.\n";
    } else {
        mostrarErrorArchivo();
    }
}

void Interfaz::menuListarRepuestos() {
    ListaResultados<Repuesto> lista;
    if (OperacionesRepuestos::listar(lista) != OK) {
        mostrarErrorArchivo();
        return;
    }
    if (lista.getCantidad() == 0) {
        cout << "No hay repuestos registrados.\n";
        return;
    }
    cout << "\n--- INVENTARIO DE REPUESTOS ---\n";
    for (int i = 0; i < lista.getCantidad(); i++) mostrarRepuesto(lista.obtener(i));
    cout << "Total de repuestos: " << lista.getCantidad() << "\n";
    avisarSiHayMas(lista.hayMas(), lista.getCantidad());
}

void Interfaz::mostrarRepuesto(const Repuesto& r) {
    cout << "ID " << r.getId() << " | " << r.getCodigo() << " | " << r.getNombre() << " | " << r.getMarca()
         << " | Precio: " << fixed << setprecision(2) << r.getPrecio()
         << " | Stock: " << r.getStock() << " (min " << r.getStockMinimo() << ")";
    if (r.tieneBajoStock()) cout << " [BAJO STOCK]";
    cout << "\n";
}
