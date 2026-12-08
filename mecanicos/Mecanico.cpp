#include "Mecanico.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"
#include <cstring>

Mecanico::Mecanico() {
    memset(static_cast<void*>(this), 0, sizeof(Mecanico));
}

Mecanico::Mecanico(const char* nombre, const char* cedula, const char* especialidad, const char* fechaIngreso)
    : Mecanico() {
    Formatos::copiarTexto(this->nombre, nombre, TAM_NOMBRE);
    Formatos::copiarTexto(this->cedula, cedula, TAM_CEDULA);
    Formatos::copiarTexto(this->especialidad, especialidad, TAM_ESPECIALIDAD);
    Formatos::convertirAMayusculas(this->especialidad);
    Formatos::copiarTexto(this->fechaIngreso, fechaIngreso, TAM_FECHA);
}

int Mecanico::getId() const { return id; }
const char* Mecanico::getNombre() const { return nombre; }
const char* Mecanico::getCedula() const { return cedula; }
const char* Mecanico::getEspecialidad() const { return especialidad; }
const char* Mecanico::getFechaIngreso() const { return fechaIngreso; }
bool Mecanico::estaEliminado() const { return eliminado; }
time_t Mecanico::getFechaCreacion() const { return fechaCreacion; }
time_t Mecanico::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Mecanico::setNombre(const char* nuevo) {
    if (Validaciones::esTextoVacio(nuevo)) return false;
    Formatos::copiarTexto(nombre, nuevo, TAM_NOMBRE);
    return true;
}

bool Mecanico::setEspecialidad(const char* nueva) {
    // se prueba en una copia: si no es valida, la especialidad vieja no se toca
    char candidata[TAM_ESPECIALIDAD];
    Formatos::copiarTexto(candidata, nueva, TAM_ESPECIALIDAD);
    Formatos::convertirAMayusculas(candidata);
    if (!Validaciones::esEspecialidadValida(candidata)) return false;
    Formatos::copiarTexto(especialidad, candidata, TAM_ESPECIALIDAD);
    return true;
}

bool Mecanico::estaCompleto() const {
    if (Validaciones::esTextoVacio(nombre)) return false;
    if (!Validaciones::esCedulaValida(cedula)) return false;
    if (!Validaciones::esEspecialidadValida(especialidad)) return false;
    if (!Validaciones::esFechaValida(fechaIngreso)) return false;
    return true;
}

int Mecanico::tamano() {
    return (int)sizeof(Mecanico);
}

void Mecanico::asignarId(int nuevoId) { id = nuevoId; }

void Mecanico::registrarCreacion(time_t momento) {
    fechaCreacion = momento;
    fechaUltimaModificacion = momento;
}

void Mecanico::registrarModificacion(time_t momento) { fechaUltimaModificacion = momento; }

void Mecanico::marcarEliminado() { eliminado = true; }
