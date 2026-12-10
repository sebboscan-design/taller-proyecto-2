#include "Interfaz.hpp"
#include "../reportes/OperacionesReportes.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../utilidades/ListaResultados.hpp"
#include "../utilidades/Formatos.hpp"
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

void Interfaz::menuReportes() {
    int opcion = -1;
    do {
        cout << "\n--- REPORTES ---\n";
        cout << "1. Historial de vehiculo\n";
        cout << "2. Repuestos mas utilizados\n";
        cout << "3. Facturacion por mecanico\n";
        cout << "0. Volver\n";
        opcion = leerOpcion("Seleccione una opcion", 0, 3);

        switch (opcion) {
            case 1: menuHistorialVehiculo(); break;
            case 2: menuRepuestosMasUtilizados(); break;
            case 3: menuFacturacionPorMecanico(); break;
        }
    } while (opcion != 0 && opcion != -1);
}

void Interfaz::menuHistorialVehiculo() {
    char placa[Vehiculo::TAM_PLACA];
    if (!leerTexto("Placa del vehiculo: ", placa, Vehiculo::TAM_PLACA)) return;
    Formatos::convertirAMayusculas(placa);

    Vehiculo vehiculo;
    ListaResultados<OrdenServicio> ordenes;
    float facturado = 0;
    Resultado res = OperacionesReportes::historialVehiculo(placa, vehiculo, ordenes, facturado);
    if (res == ERROR_NO_EXISTE) {
        cout << "No hay un vehiculo activo con la placa '" << placa << "'.\n";
        return;
    }
    if (res != OK) {
        mostrarErrorArchivo();
        return;
    }

    cout << "\n=== HISTORIAL DE " << vehiculo.getPlaca() << " ===\n";
    cout << vehiculo.getMarca() << " " << vehiculo.getModelo() << " " << vehiculo.getAnio() << " | "
         << vehiculo.getKilometraje() << " km | Dueno: " << vehiculo.getNombrePropietario() << "\n\n";
    if (ordenes.getCantidad() == 0) {
        cout << "Este vehiculo no tiene ordenes.\n";
    } else {
        imprimirEncabezadoOrdenes();
        for (int i = 0; i < ordenes.getCantidad(); i++) mostrarFilaOrden(ordenes.obtener(i));
        avisarSiHayMas(ordenes.hayMas(), ordenes.getCantidad());
    }
    cout << "Total facturado (solo ordenes CERRADAS): " << fixed << setprecision(2) << facturado << "\n";
}

void Interfaz::menuRepuestosMasUtilizados() {
    TopRepuestos top;
    if (OperacionesReportes::repuestosMasUtilizados(top) != OK) {
        mostrarErrorArchivo();
        return;
    }
    cout << "\n=== REPUESTOS MAS UTILIZADOS (ordenes CERRADAS) ===\n";
    if (top.getCantidad() == 0) {
        cout << "Todavia no hay repuestos usados en ordenes cerradas.\n";
        return;
    }
    cout << left << setw(5) << "#" << setw(12) << "CODIGO" << setw(32) << "NOMBRE" << right << setw(9)
         << "UNIDADES" << "\n";
    cout << Formatos::lineaSeparadora(58, '-') << "\n";
    for (int i = 0; i < top.getCantidad(); i++) {
        const FilaTopRepuesto& fila = top.obtener(i);
        cout << left << setw(5) << i + 1 << setw(12) << fila.repuesto.getCodigo()
             << setw(32) << Formatos::recortar(fila.repuesto.getNombre(), 31)
             << right << setw(9) << fila.unidades << "\n";
    }
}

void Interfaz::menuFacturacionPorMecanico() {
    ListaResultados<FilaFacturacion> lista;
    if (OperacionesReportes::facturacionPorMecanico(lista) != OK) {
        mostrarErrorArchivo();
        return;
    }
    cout << "\n=== FACTURACION POR MECANICO (ordenes CERRADAS) ===\n";
    if (lista.getCantidad() == 0) {
        cout << "No hay mecanicos registrados.\n";
        return;
    }
    cout << "+------------------------------+---------+-----------+-----------+\n";
    cout << "| " << left << setw(29) << "Mecanico" << "| " << setw(8) << "Ordenes"
         << "| " << setw(10) << "M. obra" << "| " << setw(10) << "Repuestos" << "|\n";
    cout << "+------------------------------+---------+-----------+-----------+\n";
    for (int i = 0; i < lista.getCantidad(); i++) {
        const FilaFacturacion& f = lista.obtener(i);
        string nombre = f.mecanico.getNombre();
        if (f.mecanico.estaEliminado()) nombre += " (BAJA)";
        cout << "| " << left << setw(29) << nombre.substr(0, 28) << "| " << right << setw(7) << f.ordenesCerradas
             << " | " << setw(9) << fixed << setprecision(2) << f.manoObra
             << " | " << setw(9) << f.repuestos << " |\n";
    }
    cout << "+------------------------------+---------+-----------+-----------+\n" << left;
    avisarSiHayMas(lista.hayMas(), lista.getCantidad());
}
