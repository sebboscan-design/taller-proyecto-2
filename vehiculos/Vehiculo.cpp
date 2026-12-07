#include "Vehiculo.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"
#include <cstring>

Vehiculo::Vehiculo() {
    // todos los bytes en cero, incluido el relleno (ver Taller.cpp)
    memset(static_cast<void*>(this), 0, sizeof(Vehiculo));
}

Vehiculo::Vehiculo(const char* placa, const char* marca, const char* modelo, int anio, int kilometraje,
                   const char* nombrePropietario, const char* cedulaPropietario,
                   const char* telefonoPropietario)
    : Vehiculo() {
    Formatos::copiarTexto(this->placa, placa, TAM_PLACA);
    Formatos::convertirAMayusculas(this->placa);
    Formatos::copiarTexto(this->marca, marca, TAM_MARCA);
    Formatos::copiarTexto(this->modelo, modelo, TAM_MODELO);
    this->anio = anio;
    this->kilometraje = kilometraje;
    Formatos::copiarTexto(this->nombrePropietario, nombrePropietario, TAM_NOMBRE);
    Formatos::copiarTexto(this->cedulaPropietario, cedulaPropietario, TAM_CEDULA);
    Formatos::copiarTexto(this->telefonoPropietario, telefonoPropietario, TAM_TELEFONO);
}

int Vehiculo::getId() const { return id; }
const char* Vehiculo::getPlaca() const { return placa; }
const char* Vehiculo::getMarca() const { return marca; }
const char* Vehiculo::getModelo() const { return modelo; }
int Vehiculo::getAnio() const { return anio; }
int Vehiculo::getKilometraje() const { return kilometraje; }
const char* Vehiculo::getNombrePropietario() const { return nombrePropietario; }
const char* Vehiculo::getCedulaPropietario() const { return cedulaPropietario; }
const char* Vehiculo::getTelefonoPropietario() const { return telefonoPropietario; }
bool Vehiculo::estaEliminado() const { return eliminado; }
time_t Vehiculo::getFechaCreacion() const { return fechaCreacion; }
time_t Vehiculo::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Vehiculo::esAnioValido(int valor) {
    return Validaciones::estaEnRango(valor, ANIO_MINIMO, ANIO_MAXIMO);
}

bool Vehiculo::esTextoObligatorioValido(const char* texto) {
    return !Validaciones::esTextoVacio(texto);
}

bool Vehiculo::setMarca(const char* nueva) {
    if (!esTextoObligatorioValido(nueva)) return false;
    Formatos::copiarTexto(marca, nueva, TAM_MARCA);
    return true;
}

bool Vehiculo::setModelo(const char* nuevo) {
    if (!esTextoObligatorioValido(nuevo)) return false;
    Formatos::copiarTexto(modelo, nuevo, TAM_MODELO);
    return true;
}

bool Vehiculo::setAnio(int nuevo) {
    if (!esAnioValido(nuevo)) return false; // anio = 1900 -> rechazado (Caso de Uso 3)
    anio = nuevo;
    return true;
}

bool Vehiculo::setKilometraje(int nuevo) {
    // el odometro no retrocede. Como kilometraje nunca es negativo, esto
    // tambien rechaza cualquier valor negativo
    if (nuevo < kilometraje) return false;
    kilometraje = nuevo;
    return true;
}

bool Vehiculo::setNombrePropietario(const char* nuevo) {
    if (!esTextoObligatorioValido(nuevo)) return false;
    Formatos::copiarTexto(nombrePropietario, nuevo, TAM_NOMBRE);
    return true;
}

bool Vehiculo::setCedulaPropietario(const char* nueva) {
    if (!Validaciones::esCedulaValida(nueva)) return false;
    Formatos::copiarTexto(cedulaPropietario, nueva, TAM_CEDULA);
    return true;
}

bool Vehiculo::setTelefonoPropietario(const char* nuevo) {
    Formatos::copiarTexto(telefonoPropietario, nuevo, TAM_TELEFONO);
    return true;
}

bool Vehiculo::estaCompleto() const {
    if (!Validaciones::esPlacaValida(placa)) return false;
    if (!esTextoObligatorioValido(marca) || !esTextoObligatorioValido(modelo)) return false;
    if (!esTextoObligatorioValido(nombrePropietario)) return false;
    if (!esAnioValido(anio)) return false;
    if (kilometraje < 0) return false;
    if (!Validaciones::esCedulaValida(cedulaPropietario)) return false;
    return true;
}

int Vehiculo::tamano() {
    return (int)sizeof(Vehiculo);
}

void Vehiculo::asignarId(int nuevoId) { id = nuevoId; }

void Vehiculo::registrarCreacion(time_t momento) {
    fechaCreacion = momento;
    fechaUltimaModificacion = momento;
}

void Vehiculo::registrarModificacion(time_t momento) { fechaUltimaModificacion = momento; }

void Vehiculo::marcarEliminado() { eliminado = true; }
