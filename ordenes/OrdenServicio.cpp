#include "OrdenServicio.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"
#include <cstring>

OrdenServicio::OrdenServicio() {
    // todo en cero, incluidas las 15 lineas y los bytes de relleno
    memset(static_cast<void*>(this), 0, sizeof(OrdenServicio));
}

OrdenServicio::OrdenServicio(int idVehiculo, int idMecanico, const char* fechaApertura,
                             const char* descripcionFalla, int kilometrajeIngreso)
    : OrdenServicio() {
    this->idVehiculo = idVehiculo;
    this->idMecanico = idMecanico;
    Formatos::copiarTexto(this->fechaApertura, fechaApertura, TAM_FECHA);
    cambiarEstado(ESTADO_ABIERTA);
    Formatos::copiarTexto(this->descripcionFalla, descripcionFalla, TAM_DESCRIPCION);
    this->kilometrajeIngreso = kilometrajeIngreso;
    manoObra = 0;
    numLineas = 0;
}

int OrdenServicio::getId() const { return id; }
int OrdenServicio::getIdVehiculo() const { return idVehiculo; }
int OrdenServicio::getIdMecanico() const { return idMecanico; }
const char* OrdenServicio::getFechaApertura() const { return fechaApertura; }
const char* OrdenServicio::getFechaCierre() const { return fechaCierre; }
const char* OrdenServicio::getEstado() const { return estado; }
const char* OrdenServicio::getDescripcionFalla() const { return descripcionFalla; }
int OrdenServicio::getKilometrajeIngreso() const { return kilometrajeIngreso; }
float OrdenServicio::getManoObra() const { return manoObra; }
int OrdenServicio::getNumLineas() const { return numLineas; }
bool OrdenServicio::estaEliminado() const { return eliminado; }
time_t OrdenServicio::getFechaCreacion() const { return fechaCreacion; }
time_t OrdenServicio::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

DetalleOrden OrdenServicio::getLinea(int posicion) const {
    if (posicion < 0 || posicion >= MAX_LINEAS) return DetalleOrden();
    return lineas[posicion];
}

bool OrdenServicio::estaAbierta() const { return strcmp(estado, ESTADO_ABIERTA) == 0; }
bool OrdenServicio::estaCerrada() const { return strcmp(estado, ESTADO_CERRADA) == 0; }
bool OrdenServicio::estaAnulada() const { return strcmp(estado, ESTADO_ANULADA) == 0; }

int OrdenServicio::buscarLinea(int idRepuesto) const {
    for (int i = 0; i < numLineas; i++) {
        if (lineas[i].getIdRepuesto() == idRepuesto) return i;
    }
    return -1;
}

bool OrdenServicio::contieneRepuesto(int idRepuesto) const {
    return buscarLinea(idRepuesto) != -1;
}

int OrdenServicio::unidadesDeRepuesto(int idRepuesto) const {
    int posicion = buscarLinea(idRepuesto);
    return posicion == -1 ? 0 : lineas[posicion].getCantidad();
}

Resultado OrdenServicio::agregarLinea(int idRepuesto, int cantidad, float precioActual) {
    if (!estaAbierta()) return ERROR_ESTADO_INVALIDO;
    if (cantidad <= 0) return ERROR_DATO_INVALIDO;

    int posicion = buscarLinea(idRepuesto);
    if (posicion != -1) {
        // ya estaba: se suma a su linea y se queda con el precio que tenia
        lineas[posicion].sumarCantidad(cantidad);
        return OK;
    }
    if (numLineas == MAX_LINEAS) return ERROR_LIMITE_LINEAS;

    lineas[numLineas] = DetalleOrden(idRepuesto, cantidad, precioActual);
    numLineas++;
    return OK;
}

Resultado OrdenServicio::quitarLinea(int idRepuesto, int& unidadesQuitadas) {
    if (!estaAbierta()) return ERROR_ESTADO_INVALIDO;
    int posicion = buscarLinea(idRepuesto);
    if (posicion == -1) return ERROR_REPUESTO_NO_ESTA;

    unidadesQuitadas = lineas[posicion].getCantidad();

    // se corren las lineas de despues para tapar el hueco (como en el Proyecto 1)
    for (int i = posicion; i < numLineas - 1; i++) {
        lineas[i] = lineas[i + 1];
    }
    numLineas--;
    lineas[numLineas] = DetalleOrden(); // la que sobra queda en cero
    return OK;
}

float OrdenServicio::calcularSubtotalRepuestos() const {
    float subtotal = 0;
    for (int i = 0; i < numLineas; i++) {
        subtotal += lineas[i].calcularTotal();
    }
    return subtotal;
}

float OrdenServicio::calcularTotal() const {
    return calcularSubtotalRepuestos() + manoObra;
}

Resultado OrdenServicio::cerrar(float manoDeObra, const char* fecha) {
    if (!estaAbierta()) return ERROR_ESTADO_INVALIDO;
    if (manoDeObra < 0) return ERROR_DATO_INVALIDO;
    if (numLineas == 0 && manoDeObra == 0) return ERROR_ORDEN_VACIA;

    manoObra = manoDeObra;
    cambiarEstado(ESTADO_CERRADA);
    Formatos::copiarTexto(fechaCierre, fecha, TAM_FECHA);
    return OK;
}

bool OrdenServicio::anular() {
    if (estaAnulada()) return false;
    cambiarEstado(ESTADO_ANULADA);
    return true;
}

bool OrdenServicio::estaCompleto() const {
    if (idVehiculo < 1 || idMecanico < 1) return false;
    if (!Validaciones::esFechaValida(fechaApertura)) return false;
    if (Validaciones::esTextoVacio(descripcionFalla)) return false;
    if (!estaAbierta() && !estaCerrada() && !estaAnulada()) return false;
    if (!Validaciones::estaEnRango(numLineas, 0, MAX_LINEAS)) return false;
    if (manoObra < 0) return false;
    return true;
}

int OrdenServicio::tamano() {
    return (int)sizeof(OrdenServicio);
}

void OrdenServicio::cambiarEstado(const char* nuevoEstado) {
    Formatos::copiarTexto(estado, nuevoEstado, TAM_ESTADO);
}

void OrdenServicio::asignarId(int nuevoId) { id = nuevoId; }

void OrdenServicio::registrarCreacion(time_t momento) {
    fechaCreacion = momento;
    fechaUltimaModificacion = momento;
}

void OrdenServicio::registrarModificacion(time_t momento) { fechaUltimaModificacion = momento; }

void OrdenServicio::marcarEliminado() { eliminado = true; }
