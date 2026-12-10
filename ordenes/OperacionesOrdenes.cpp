#include "OperacionesOrdenes.hpp"
#include "OrdenServicio.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include "../vehiculos/OperacionesVehiculos.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../mecanicos/OperacionesMecanicos.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../repuestos/OperacionesRepuestos.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../persistencia/Rutas.hpp"
#include "../utilidades/ListaResultados.hpp"
#include "../utilidades/Formatos.hpp"
#include <cstring>

// Lee un repuesto aunque este eliminado: una orden vieja puede tener un
// repuesto que despues se dio de baja y su stock igual tiene que volver.
static bool leerRepuestoDeLinea(int idRepuesto, Repuesto& destino) {
    Resultado lectura = OperacionesRepuestos::obtenerPorId(idRepuesto, destino);
    return lectura == OK || lectura == ERROR_ELIMINADO;
}

Resultado OperacionesOrdenes::abrir(int idVehiculo, int idMecanico, int kilometrajeIngreso,
                                    const char* descripcionFalla, int& idNuevaOrden) {
    // ---------- primero TODAS las validaciones ----------
    Vehiculo vehiculo;
    Resultado lecturaVehiculo = OperacionesVehiculos::obtenerPorId(idVehiculo, vehiculo);
    if (lecturaVehiculo == ERROR_ARCHIVO) return ERROR_ARCHIVO;
    if (lecturaVehiculo != OK) return ERROR_VEHICULO_NO_DISPONIBLE;

    Mecanico mecanico;
    Resultado lecturaMecanico = OperacionesMecanicos::obtenerPorId(idMecanico, mecanico);
    if (lecturaMecanico == ERROR_ARCHIVO) return ERROR_ARCHIVO;
    if (lecturaMecanico == ERROR_NO_EXISTE) return ERROR_MECANICO_NO_EXISTE;
    if (lecturaMecanico == ERROR_ELIMINADO) return ERROR_MECANICO_DE_BAJA;

    char hoy[OrdenServicio::TAM_FECHA];
    Formatos::fechaActual(hoy);
    OrdenServicio orden(idVehiculo, idMecanico, hoy, descripcionFalla, kilometrajeIngreso);
    if (!orden.estaCompleto()) return ERROR_DATO_INVALIDO; // la falla vino vacia

    int ordenAbierta;
    Resultado abierta = buscarAbiertaDeVehiculo(idVehiculo, ordenAbierta);
    if (abierta == ERROR_ARCHIVO) return ERROR_ARCHIVO;
    if (abierta == OK) return ERROR_VEHICULO_CON_ORDEN_ABIERTA;

    int abiertasMecanico = contarAbiertasDeMecanico(idMecanico);
    if (abiertasMecanico < 0) return ERROR_ARCHIVO;
    if (abiertasMecanico >= MAX_ABIERTAS_POR_MECANICO) return ERROR_MECANICO_SIN_CUPO;

    // la regla "el km solo sube" es del vehiculo: se prueba en una copia
    Vehiculo vehiculoActualizado = vehiculo;
    if (!vehiculoActualizado.setKilometraje(kilometrajeIngreso)) return ERROR_KILOMETRAJE_MENOR;

    // ---------- escrituras: 1) la orden  2) el km del vehiculo ----------
    if (!GestorArchivos::guardar(RUTA_ORDENES, orden)) return ERROR_ARCHIVO;
    if (!GestorArchivos::sobrescribir(RUTA_VEHICULOS, vehiculoActualizado)) return ERROR_ARCHIVO;

    idNuevaOrden = orden.getId();
    return OK;
}

Resultado OperacionesOrdenes::agregarRepuesto(int idOrden, int idRepuesto, int cantidad) {
    OrdenServicio orden;
    Resultado lecturaOrden = obtenerPorId(idOrden, orden);
    if (lecturaOrden != OK) return lecturaOrden;
    if (!orden.estaAbierta()) return ERROR_ESTADO_INVALIDO;

    Repuesto repuesto;
    Resultado lecturaRepuesto = OperacionesRepuestos::obtenerPorId(idRepuesto, repuesto);
    if (lecturaRepuesto != OK) return lecturaRepuesto;

    // las dos reglas se prueban sobre las copias en memoria, antes de escribir.
    // Primero el stock y despues el limite: el mismo orden de mensajes del P2
    float precioActual = repuesto.getPrecio();
    Resultado stock = repuesto.descontarStock(cantidad);  // DATO_INVALIDO o STOCK_INSUFICIENTE
    if (stock != OK) return stock;
    Resultado linea = orden.agregarLinea(idRepuesto, cantidad, precioActual); // LIMITE_LINEAS
    if (linea != OK) return linea;

    // escritura 1: el stock baja. Escritura 2: la linea en la orden.
    // Si se corta en medio, falta stock pero nunca sobra
    if (!GestorArchivos::sobrescribir(RUTA_REPUESTOS, repuesto)) return ERROR_ARCHIVO;
    if (!GestorArchivos::sobrescribir(RUTA_ORDENES, orden)) return ERROR_ARCHIVO;
    return OK;
}

Resultado OperacionesOrdenes::quitarRepuesto(int idOrden, int idRepuesto) {
    OrdenServicio orden;
    Resultado lecturaOrden = obtenerPorId(idOrden, orden);
    if (lecturaOrden != OK) return lecturaOrden;

    int unidades = 0;
    Resultado quitada = orden.quitarLinea(idRepuesto, unidades); // ESTADO_INVALIDO o REPUESTO_NO_ESTA
    if (quitada != OK) return quitada;

    Repuesto repuesto;
    if (!leerRepuestoDeLinea(idRepuesto, repuesto)) return ERROR_ARCHIVO;
    if (!repuesto.aumentarStock(unidades)) return ERROR_DATO_INVALIDO; // solo con una linea corrupta

    // escritura 1: se quita la linea. Escritura 2: vuelve el stock
    if (!GestorArchivos::sobrescribir(RUTA_ORDENES, orden)) return ERROR_ARCHIVO;
    if (!GestorArchivos::sobrescribir(RUTA_REPUESTOS, repuesto)) return ERROR_ARCHIVO;
    return OK;
}

Resultado OperacionesOrdenes::cerrar(int idOrden, float manoObra) {
    OrdenServicio orden;
    Resultado lecturaOrden = obtenerPorId(idOrden, orden);
    if (lecturaOrden != OK) return lecturaOrden;

    char hoy[OrdenServicio::TAM_FECHA];
    Formatos::fechaActual(hoy);
    Resultado cierre = orden.cerrar(manoObra, hoy);
    if (cierre != OK) return cierre;

    if (!GestorArchivos::sobrescribir(RUTA_ORDENES, orden)) return ERROR_ARCHIVO;
    return OK;
}

Resultado OperacionesOrdenes::anular(int idOrden) {
    OrdenServicio orden;
    Resultado lecturaOrden = obtenerPorId(idOrden, orden);
    if (lecturaOrden != OK) return lecturaOrden;
    if (!orden.anular()) return ERROR_ESTADO_INVALIDO; // ya estaba ANULADA

    // antes de escribir nada se revisa que todos los repuestos se puedan leer
    for (int i = 0; i < orden.getNumLineas(); i++) {
        Repuesto repuesto;
        if (!leerRepuestoDeLinea(orden.getLinea(i).getIdRepuesto(), repuesto)) return ERROR_ARCHIVO;
    }

    // escritura 1: la orden queda ANULADA. Despues se devuelve el stock linea por linea
    if (!GestorArchivos::sobrescribir(RUTA_ORDENES, orden)) return ERROR_ARCHIVO;

    for (int i = 0; i < orden.getNumLineas(); i++) {
        DetalleOrden linea = orden.getLinea(i);
        Repuesto repuesto;
        if (!leerRepuestoDeLinea(linea.getIdRepuesto(), repuesto)) return ERROR_ARCHIVO;
        repuesto.aumentarStock(linea.getCantidad());
        if (!GestorArchivos::sobrescribir(RUTA_REPUESTOS, repuesto)) return ERROR_ARCHIVO;
    }
    return OK;
}

Resultado OperacionesOrdenes::obtenerPorId(int id, OrdenServicio& destino) {
    ResultadoArchivo lectura = GestorArchivos::leerPorId(RUTA_ORDENES, id, destino);
    if (lectura == ARCHIVO_ERROR) return ERROR_ARCHIVO;
    if (lectura == ARCHIVO_ID_NO_EXISTE) return ERROR_NO_EXISTE;
    return OK;
}

Resultado OperacionesOrdenes::juntar(const char* estado, int idVehiculo, ListaResultados<OrdenServicio>& resultado) {
    resultado.limpiar();
    bool leido = GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& actual) {
        if (estado[0] != '\0' && strcmp(actual.getEstado(), estado) != 0) return true;
        if (idVehiculo != 0 && actual.getIdVehiculo() != idVehiculo) return true;
        return resultado.agregar(actual);
    });
    return leido ? OK : ERROR_ARCHIVO;
}

Resultado OperacionesOrdenes::listar(ListaResultados<OrdenServicio>& resultado) {
    return juntar("", 0, resultado);
}

Resultado OperacionesOrdenes::listarPorEstado(const char* estado, ListaResultados<OrdenServicio>& resultado) {
    return juntar(estado, 0, resultado);
}

Resultado OperacionesOrdenes::listarPorVehiculo(int idVehiculo, ListaResultados<OrdenServicio>& resultado) {
    return juntar("", idVehiculo, resultado);
}

Resultado OperacionesOrdenes::buscarAbiertaDeVehiculo(int idVehiculo, int& idOrden) {
    bool encontrada = false;
    bool leido = GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& actual) {
        if (actual.getIdVehiculo() == idVehiculo && actual.estaAbierta()) {
            idOrden = actual.getId();
            encontrada = true;
            return false;
        }
        return true;
    });
    if (!leido) return ERROR_ARCHIVO;
    return encontrada ? OK : ERROR_NO_EXISTE;
}

int OperacionesOrdenes::contarDeVehiculo(int idVehiculo) {
    int cuenta = 0;
    bool leido = GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& actual) {
        if (actual.getIdVehiculo() == idVehiculo) cuenta++;
        return true;
    });
    return leido ? cuenta : -1;
}

int OperacionesOrdenes::contarAbiertasDeMecanico(int idMecanico) {
    int cuenta = 0;
    bool leido = GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& actual) {
        if (actual.getIdMecanico() == idMecanico && actual.estaAbierta()) cuenta++;
        return true;
    });
    return leido ? cuenta : -1;
}

int OperacionesOrdenes::contarConRepuesto(int idRepuesto) {
    int cuenta = 0;
    bool leido = GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& actual) {
        if (actual.contieneRepuesto(idRepuesto)) cuenta++;
        return true;
    });
    return leido ? cuenta : -1;
}
