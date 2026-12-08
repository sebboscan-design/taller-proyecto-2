#include "Repuesto.hpp"
#include "../utilidades/Validaciones.hpp"
#include "../utilidades/Formatos.hpp"
#include <cstring>

Repuesto::Repuesto() {
    memset(static_cast<void*>(this), 0, sizeof(Repuesto));
}

Repuesto::Repuesto(const char* codigo, const char* nombre, const char* marca,
                   float precio, int stock, int stockMinimo)
    : Repuesto() {
    Formatos::copiarTexto(this->codigo, codigo, TAM_CODIGO);
    Formatos::convertirAMayusculas(this->codigo);
    Formatos::copiarTexto(this->nombre, nombre, TAM_NOMBRE);
    Formatos::copiarTexto(this->marca, marca, TAM_MARCA);
    this->precio = precio;
    this->stock = stock;
    this->stockMinimo = stockMinimo;
}

int Repuesto::getId() const { return id; }
const char* Repuesto::getCodigo() const { return codigo; }
const char* Repuesto::getNombre() const { return nombre; }
const char* Repuesto::getMarca() const { return marca; }
float Repuesto::getPrecio() const { return precio; }
int Repuesto::getStock() const { return stock; }
int Repuesto::getStockMinimo() const { return stockMinimo; }
bool Repuesto::estaEliminado() const { return eliminado; }
time_t Repuesto::getFechaCreacion() const { return fechaCreacion; }
time_t Repuesto::getFechaUltimaModificacion() const { return fechaUltimaModificacion; }

bool Repuesto::setNombre(const char* nuevo) {
    if (Validaciones::esTextoVacio(nuevo)) return false;
    Formatos::copiarTexto(nombre, nuevo, TAM_NOMBRE);
    return true;
}

bool Repuesto::setMarca(const char* nueva) {
    if (Validaciones::esTextoVacio(nueva)) return false;
    Formatos::copiarTexto(marca, nueva, TAM_MARCA);
    return true;
}

bool Repuesto::setPrecio(float nuevo) {
    if (nuevo <= 0) return false;
    precio = nuevo;
    return true;
}

bool Repuesto::setStockMinimo(int nuevo) {
    if (nuevo < 0) return false;
    stockMinimo = nuevo;
    return true;
}

bool Repuesto::aumentarStock(int cantidad) {
    if (cantidad <= 0) return false;
    stock += cantidad;
    return true;
}

Resultado Repuesto::descontarStock(int cantidad) {
    if (cantidad <= 0) return ERROR_DATO_INVALIDO;
    if (stock < cantidad) return ERROR_STOCK_INSUFICIENTE; // nunca queda negativo
    stock -= cantidad;
    return OK;
}

bool Repuesto::tieneBajoStock() const {
    return stock <= stockMinimo;
}

bool Repuesto::estaCompleto() const {
    if (Validaciones::esTextoVacio(codigo) || Validaciones::esTextoVacio(nombre) ||
        Validaciones::esTextoVacio(marca)) {
        return false;
    }
    if (precio <= 0 || stock < 0 || stockMinimo < 0) return false;
    return true;
}

int Repuesto::tamano() {
    return (int)sizeof(Repuesto);
}

void Repuesto::asignarId(int nuevoId) { id = nuevoId; }

void Repuesto::registrarCreacion(time_t momento) {
    fechaCreacion = momento;
    fechaUltimaModificacion = momento;
}

void Repuesto::registrarModificacion(time_t momento) { fechaUltimaModificacion = momento; }

void Repuesto::marcarEliminado() { eliminado = true; }
