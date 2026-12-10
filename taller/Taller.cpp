#include "Taller.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"
#include <cstring>

Taller::Taller() {
    // Se ponen en cero TODOS los bytes, incluidos los de relleno que mete el
    // compilador entre campos. Asi en el archivo nunca queda basura de memoria
    // (igual que el memset del Proyecto 2). El cast a void* le dice a g++ que
    // es intencional: sin el, -Wall avisa porque la clase tiene constructor propio.
    memset(static_cast<void*>(this), 0, sizeof(Taller));
}

Taller::Taller(const char* nombre, const char* rif, const char* direccion, const char* telefono)
    : Taller() {
    Formatos::copiarTexto(this->nombre, nombre, TAM_NOMBRE);
    Formatos::copiarTexto(this->rif, rif, TAM_RIF);
    Formatos::copiarTexto(this->direccion, direccion, TAM_DIRECCION);
    Formatos::copiarTexto(this->telefono, telefono, TAM_TELEFONO);
}

const char* Taller::getNombre() const { return nombre; }
const char* Taller::getRif() const { return rif; }
const char* Taller::getDireccion() const { return direccion; }
const char* Taller::getTelefono() const { return telefono; }
time_t Taller::getFechaCreacion() const { return fechaCreacion; }
time_t Taller::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Taller::setNombre(const char* nuevo) {
    if (Validaciones::esTextoVacio(nuevo)) return false;
    Formatos::copiarTexto(nombre, nuevo, TAM_NOMBRE);
    return true;
}

bool Taller::setDireccion(const char* nueva) {
    Formatos::copiarTexto(direccion, nueva, TAM_DIRECCION);
    return true;
}

bool Taller::setTelefono(const char* nuevo) {
    Formatos::copiarTexto(telefono, nuevo, TAM_TELEFONO);
    return true;
}

bool Taller::estaCompleto() const {
    return !Validaciones::esTextoVacio(nombre) && !Validaciones::esTextoVacio(rif);
}

int Taller::tamano() {
    return (int)sizeof(Taller);
}

void Taller::registrarCreacion(time_t momento) {
    fechaCreacion = momento;
    fechaUltimaModificacion = momento;
}
