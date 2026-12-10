#include "Interfaz.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../ordenes/OperacionesOrdenes.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include "../vehiculos/OperacionesVehiculos.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../repuestos/OperacionesRepuestos.hpp"
#include "../utilidades/ListaResultados.hpp"
#include "../utilidades/Formatos.hpp"
#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

void Interfaz::menuOrdenes() {
    int opcion = -1;
    do {
        cout << "\n--- MENU ORDENES DE SERVICIO ---\n";
        cout << "1. Abrir orden\n";
        cout << "2. Agregar repuesto a orden\n";
        cout << "3. Quitar repuesto de orden\n";
        cout << "4. Cerrar orden\n";
        cout << "5. Anular orden\n";
        cout << "6. Ver detalle de orden\n";
        cout << "7. Listar ordenes\n";
        cout << "0. Volver\n";
        opcion = leerOpcion("Seleccione una opcion", 0, 7);

        switch (opcion) {
            case 1: menuAbrirOrden(); break;
            case 2: menuAgregarRepuestoOrden(); break;
            case 3: menuQuitarRepuestoOrden(); break;
            case 4: menuCerrarOrden(); break;
            case 5: menuAnularOrden(); break;
            case 6: menuVerDetalleOrden(); break;
            case 7: menuListarOrdenes(); break;
        }
    } while (opcion != 0 && opcion != -1);
}

// Pide el numero de orden y la lee. true si existe
bool Interfaz::pedirOrden(const char* mensaje, OrdenServicio& orden) {
    int id;
    if (!leerEntero(mensaje, id)) return false;
    Resultado res = OperacionesOrdenes::obtenerPorId(id, orden);
    if (res == ERROR_NO_EXISTE) {
        cout << "No existe la orden #" << id << ".\n";
        return false;
    }
    if (res != OK) {
        mostrarErrorArchivo();
        return false;
    }
    return true;
}

// Mensaje para cuando la orden no esta en el estado que hace falta
void Interfaz::avisarEstado(const OrdenServicio& orden) {
    cout << "ERROR: La orden #" << orden.getId() << " esta " << orden.getEstado() << " y no puede modificarse.\n";
}

void Interfaz::menuAbrirOrden() {
    cout << "\n--- ABRIR ORDEN (Escriba CANCELAR para abortar) ---\n";
    char placa[Vehiculo::TAM_PLACA];
    if (!leerTexto("Placa del vehiculo: ", placa, Vehiculo::TAM_PLACA)) return;
    Formatos::convertirAMayusculas(placa);

    Vehiculo vehiculo;
    Resultado busqueda = OperacionesVehiculos::obtenerPorPlaca(placa, vehiculo);
    if (busqueda == ERROR_NO_EXISTE) {
        cout << "ERROR: No hay un vehiculo activo con la placa '" << placa << "'.\n";
        return;
    }
    if (busqueda != OK) {
        mostrarErrorArchivo();
        return;
    }

    int idMecanico, kilometraje;
    char falla[OrdenServicio::TAM_DESCRIPCION];
    if (!leerEntero("ID del mecanico: ", idMecanico)) return;
    if (!leerEntero("Kilometraje de ingreso: ", kilometraje)) return;
    if (!leerTexto("Descripcion de la falla: ", falla, OrdenServicio::TAM_DESCRIPCION)) return;

    if (!confirmar("Confirma la apertura de la orden? (S/N): ")) {
        cout << "Operacion cancelada.\n";
        return;
    }

    int idNueva = 0;
    Resultado res = OperacionesOrdenes::abrir(vehiculo.getId(), idMecanico, kilometraje, falla, idNueva);
    char mecanico[130];
    describirMecanico(idMecanico, mecanico, 130);

    if (res == OK) {
        cout << "Orden #" << idNueva << " abierta para " << vehiculo.getPlaca() << " con " << mecanico << ".\n";
    } else if (res == ERROR_MECANICO_NO_EXISTE) {
        cout << "ERROR: No existe un mecanico con ID " << idMecanico << ".\n";
    } else if (res == ERROR_MECANICO_DE_BAJA) {
        cout << "ERROR: El mecanico '" << mecanico << "' esta dado de baja y no puede recibir ordenes nuevas.\n";
    } else if (res == ERROR_VEHICULO_CON_ORDEN_ABIERTA) {
        int abierta = 0;
        OperacionesOrdenes::buscarAbiertaDeVehiculo(vehiculo.getId(), abierta);
        cout << "ERROR: El vehiculo '" << vehiculo.getPlaca() << "' ya tiene la orden #" << abierta << " ABIERTA.\n";
    } else if (res == ERROR_MECANICO_SIN_CUPO) {
        cout << "ERROR: El mecanico '" << mecanico << "' ya tiene "
             << OperacionesOrdenes::MAX_ABIERTAS_POR_MECANICO << " ordenes abiertas.\n";
    } else if (res == ERROR_KILOMETRAJE_MENOR) {
        cout << "ERROR: El kilometraje " << kilometraje << " es menor al ultimo registrado para '"
             << vehiculo.getPlaca() << "' (" << vehiculo.getKilometraje() << " km).\n";
    } else if (res == ERROR_DATO_INVALIDO) {
        cout << "ERROR: La descripcion de la falla no puede estar vacia.\n";
    } else if (res == ERROR_VEHICULO_NO_DISPONIBLE) {
        cout << "ERROR: El vehiculo '" << vehiculo.getPlaca() << "' no esta disponible.\n";
    } else {
        mostrarErrorArchivo();
    }
}

void Interfaz::menuAgregarRepuestoOrden() {
    cout << "\n--- AGREGAR REPUESTO A ORDEN ---\n";
    OrdenServicio orden;
    if (!pedirOrden("Numero de orden: ", orden)) return;
    if (!orden.estaAbierta()) { // solo para no pedir datos de mas; la regla esta en OrdenServicio
        avisarEstado(orden);
        return;
    }

    char codigo[Repuesto::TAM_CODIGO];
    if (!leerTexto("Codigo del repuesto: ", codigo, Repuesto::TAM_CODIGO)) return;
    Formatos::convertirAMayusculas(codigo);
    Repuesto repuesto;
    Resultado busqueda = OperacionesRepuestos::obtenerPorCodigo(codigo, repuesto);
    if (busqueda == ERROR_NO_EXISTE) {
        cout << "ERROR: No hay un repuesto activo con el codigo '" << codigo << "'.\n";
        return;
    }
    if (busqueda != OK) {
        mostrarErrorArchivo();
        return;
    }

    int cantidad;
    if (!leerEntero("Cantidad: ", cantidad)) return;

    Resultado res = OperacionesOrdenes::agregarRepuesto(orden.getId(), repuesto.getId(), cantidad);
    if (res == OK) {
        cout << cantidad << " x '" << repuesto.getNombre() << "' agregado(s) a la orden #" << orden.getId() << ".\n";
    } else if (res == ERROR_STOCK_INSUFICIENTE) {
        cout << "ERROR: Stock insuficiente de '" << repuesto.getNombre() << "'. Disponible: " << repuesto.getStock()
             << ", solicitado: " << cantidad << ".\n";
    } else if (res == ERROR_LIMITE_LINEAS) {
        cout << "ERROR: La orden #" << orden.getId() << " ya tiene " << OrdenServicio::MAX_LINEAS
             << " repuestos distintos (es el maximo). La linea no se agrego.\n";
    } else if (res == ERROR_DATO_INVALIDO) {
        cout << "ERROR: La cantidad debe ser mayor a 0 (se ingreso " << cantidad << ").\n";
    } else if (res == ERROR_ESTADO_INVALIDO) {
        avisarEstado(orden);
    } else {
        mostrarErrorArchivo();
    }
}

void Interfaz::menuQuitarRepuestoOrden() {
    cout << "\n--- QUITAR REPUESTO DE ORDEN ---\n";
    OrdenServicio orden;
    if (!pedirOrden("Numero de orden: ", orden)) return;
    if (!orden.estaAbierta()) {
        avisarEstado(orden);
        return;
    }

    char codigo[Repuesto::TAM_CODIGO];
    if (!leerTexto("Codigo del repuesto a quitar: ", codigo, Repuesto::TAM_CODIGO)) return;
    Formatos::convertirAMayusculas(codigo);
    Repuesto repuesto;
    Resultado busqueda = OperacionesRepuestos::obtenerPorCodigo(codigo, repuesto);
    if (busqueda == ERROR_NO_EXISTE) {
        cout << "ERROR: No hay un repuesto activo con el codigo '" << codigo << "'.\n";
        return;
    }
    if (busqueda != OK) {
        mostrarErrorArchivo();
        return;
    }

    Resultado res = OperacionesOrdenes::quitarRepuesto(orden.getId(), repuesto.getId());
    if (res == OK) {
        cout << "'" << repuesto.getNombre() << "' quitado de la orden #" << orden.getId()
             << ". Sus unidades volvieron al inventario.\n";
    } else if (res == ERROR_REPUESTO_NO_ESTA) {
        cout << "ERROR: La orden #" << orden.getId() << " no tiene '" << repuesto.getNombre() << "'.\n";
    } else if (res == ERROR_ESTADO_INVALIDO) {
        avisarEstado(orden);
    } else {
        mostrarErrorArchivo();
    }
}

void Interfaz::menuCerrarOrden() {
    cout << "\n--- CERRAR ORDEN ---\n";
    OrdenServicio orden;
    if (!pedirOrden("Numero de orden: ", orden)) return;
    if (!orden.estaAbierta()) {
        cout << "ERROR: La orden #" << orden.getId() << " esta " << orden.getEstado()
             << "; solo se cierran ordenes ABIERTAS.\n";
        return;
    }
    float manoObra;
    if (!leerFlotante("Costo de mano de obra: ", manoObra)) return;

    string pregunta = "Confirma el cierre de la orden #" + to_string(orden.getId()) + "? (S/N): ";
    if (!confirmar(pregunta.c_str())) {
        cout << "Operacion cancelada.\n";
        return;
    }

    Resultado res = OperacionesOrdenes::cerrar(orden.getId(), manoObra);
    if (res == OK) {
        OperacionesOrdenes::obtenerPorId(orden.getId(), orden); // se relee para mostrar el total guardado
        cout << "Orden #" << orden.getId() << " cerrada. Total: " << fixed << setprecision(2)
             << orden.calcularTotal() << "\n";
    } else if (res == ERROR_ORDEN_VACIA) {
        cout << "ERROR: La orden #" << orden.getId() << " no tiene repuestos y la mano de obra es 0.\n";
    } else if (res == ERROR_DATO_INVALIDO) {
        cout << "ERROR: La mano de obra no puede ser negativa (se ingreso " << manoObra << ").\n";
    } else if (res == ERROR_ESTADO_INVALIDO) {
        avisarEstado(orden);
    } else {
        mostrarErrorArchivo();
    }
}

void Interfaz::menuAnularOrden() {
    cout << "\n--- ANULAR ORDEN ---\n";
    OrdenServicio orden;
    if (!pedirOrden("Numero de orden: ", orden)) return;
    if (orden.estaAnulada()) {
        cout << "ERROR: La orden #" << orden.getId() << " ya esta ANULADA.\n";
        return;
    }

    string pregunta = "Seguro que desea anular la orden #" + to_string(orden.getId()) + " (" +
                      orden.getEstado() + ")? (S/N): ";
    if (!confirmar(pregunta.c_str())) {
        cout << "Operacion cancelada.\n";
        return;
    }

    Resultado res = OperacionesOrdenes::anular(orden.getId());
    if (res == OK) {
        cout << "Orden #" << orden.getId() << " anulada. Las unidades de sus " << orden.getNumLineas()
             << " linea(s) volvieron al inventario.\n";
    } else if (res == ERROR_ESTADO_INVALIDO) {
        cout << "ERROR: La orden #" << orden.getId() << " ya esta ANULADA.\n";
    } else {
        mostrarErrorArchivo();
    }
}

void Interfaz::menuVerDetalleOrden() {
    OrdenServicio orden;
    if (!pedirOrden("Numero de orden: ", orden)) return;
    mostrarDetalleOrden(orden);
}

void Interfaz::menuListarOrdenes() {
    cout << "\n--- LISTAR ORDENES ---\n";
    cout << "1. Todas\n";
    cout << "2. Por estado\n";
    cout << "3. Historial de un vehiculo\n";
    int op = leerOpcion("Seleccione una opcion", 1, 3);

    ListaResultados<OrdenServicio> lista;
    Resultado res;
    if (op == 1) {
        res = OperacionesOrdenes::listar(lista);
    } else if (op == 2) {
        cout << "1. ABIERTA\n2. CERRADA\n3. ANULADA\n";
        int e = leerOpcion("Estado", 1, 3);
        if (e < 1) return;
        const char* estados[] = {OrdenServicio::ESTADO_ABIERTA, OrdenServicio::ESTADO_CERRADA,
                                 OrdenServicio::ESTADO_ANULADA};
        res = OperacionesOrdenes::listarPorEstado(estados[e - 1], lista);
    } else if (op == 3) {
        char placa[Vehiculo::TAM_PLACA];
        if (!leerTexto("Placa del vehiculo: ", placa, Vehiculo::TAM_PLACA)) return;
        Formatos::convertirAMayusculas(placa);
        Vehiculo vehiculo;
        Resultado busqueda = OperacionesVehiculos::obtenerPorPlaca(placa, vehiculo);
        if (busqueda == ERROR_NO_EXISTE) {
            cout << "No hay un vehiculo activo con la placa '" << placa << "'.\n";
            return;
        }
        if (busqueda != OK) {
            mostrarErrorArchivo();
            return;
        }
        res = OperacionesOrdenes::listarPorVehiculo(vehiculo.getId(), lista);
    } else {
        return;
    }

    if (res != OK) {
        mostrarErrorArchivo();
        return;
    }
    if (lista.getCantidad() == 0) {
        cout << "No hay ordenes para mostrar.\n";
        return;
    }
    cout << "\n";
    imprimirEncabezadoOrdenes();
    for (int i = 0; i < lista.getCantidad(); i++) mostrarFilaOrden(lista.obtener(i));
    cout << "Total de ordenes: " << lista.getCantidad() << "\n";
    avisarSiHayMas(lista.hayMas(), lista.getCantidad());
}

// Encabezado de la tabla de ordenes (lo usan el listado y el historial)
void Interfaz::imprimirEncabezadoOrdenes() {
    cout << left << setw(7) << "ORDEN" << setw(12) << "APERTURA" << setw(28) << "VEHICULO"
         << setw(24) << "MECANICO" << setw(10) << "ESTADO" << right << setw(10) << "TOTAL" << "\n";
    cout << Formatos::lineaSeparadora(91, '-') << "\n";
}

void Interfaz::mostrarFilaOrden(const OrdenServicio& orden) {
    char vehiculo[90], mecanico[130];
    describirVehiculo(orden.getIdVehiculo(), vehiculo, 90);
    describirMecanico(orden.getIdMecanico(), mecanico, 130);
    cout << left << "#" << setw(6) << orden.getId() << setw(12) << orden.getFechaApertura()
         << setw(28) << Formatos::recortar(vehiculo, 27) << setw(24) << Formatos::recortar(mecanico, 23)
         << setw(10) << orden.getEstado() << right << setw(10) << fixed << setprecision(2)
         << orden.calcularTotal() << "\n" << left;
}

void Interfaz::mostrarDetalleOrden(const OrdenServicio& orden) {
    Vehiculo vehiculo;
    Resultado lecturaVehiculo = OperacionesVehiculos::obtenerPorId(orden.getIdVehiculo(), vehiculo);
    char mecanico[130];
    describirMecanico(orden.getIdMecanico(), mecanico, 130);

    cout << fixed << setprecision(2);
    cout << "\n+----------------------------------------------------------------+\n";
    cout << "  ORDEN DE SERVICIO #" << orden.getId() << "\n";
    cout << "+----------------------------------------------------------------+\n";
    cout << "  Estado   : " << left << setw(18) << orden.getEstado() << "Apertura: " << orden.getFechaApertura() << "\n";
    if (orden.getFechaCierre()[0] != '\0') {
        cout << "  " << setw(29) << " " << "Cierre  : " << orden.getFechaCierre() << "\n";
    }
    if (lecturaVehiculo == OK || lecturaVehiculo == ERROR_ELIMINADO) {
        cout << "  Vehiculo : " << vehiculo.getPlaca() << " - " << vehiculo.getMarca() << " " << vehiculo.getModelo()
             << " " << vehiculo.getAnio() << " (" << orden.getKilometrajeIngreso() << " km)\n";
        cout << "  Dueno    : " << vehiculo.getNombrePropietario() << "\n";
    } else {
        cout << "  Vehiculo : (ID " << orden.getIdVehiculo() << " no encontrado)\n";
    }
    cout << "  Mecanico : " << mecanico << "\n";
    cout << "  Falla    : " << orden.getDescripcionFalla() << "\n";
    cout << "+----------+---------------------------+------+---------+--------+\n";
    cout << "  " << left << setw(10) << "Codigo" << setw(28) << "Repuesto" << right << setw(5) << "Cant"
         << setw(10) << "P.Unit" << setw(9) << "Total" << "\n";
    cout << "+----------+---------------------------+------+---------+--------+\n";
    for (int i = 0; i < orden.getNumLineas(); i++) {
        DetalleOrden linea = orden.getLinea(i);
        Repuesto repuesto;
        Resultado lectura = OperacionesRepuestos::obtenerPorId(linea.getIdRepuesto(), repuesto);
        bool hay = lectura == OK || lectura == ERROR_ELIMINADO;
        cout << "  " << left << setw(10) << (hay ? repuesto.getCodigo() : "?")
             << setw(28) << (hay ? Formatos::recortar(repuesto.getNombre(), 27) : string("(no encontrado)"))
             << right << setw(5) << linea.getCantidad() << setw(10) << linea.getPrecioUnitario()
             << setw(9) << linea.calcularTotal() << "\n";
    }
    cout << "+----------+---------------------------+------+---------+--------+\n";
    cout << right << setw(55) << "Repuestos" << setw(9) << orden.calcularSubtotalRepuestos() << "\n";
    cout << setw(55) << "Mano de obra" << setw(9) << orden.getManoObra() << "\n";
    cout << setw(55) << "TOTAL" << setw(9) << orden.calcularTotal() << "\n";
    cout << "+----------------------------------------------------------------+\n" << left;
}
