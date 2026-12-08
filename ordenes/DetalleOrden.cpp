#include "DetalleOrden.hpp"

// No tiene bytes de relleno (3 campos de 4 bytes), asi que con inicializar
// los tres campos ya no queda ningun byte sin valor: no hace falta memset.
DetalleOrden::DetalleOrden() : idRepuesto(0), cantidad(0), precioUnitario(0) {}

DetalleOrden::DetalleOrden(int idRepuesto, int cantidad, float precioUnitario)
    : idRepuesto(idRepuesto), cantidad(cantidad), precioUnitario(precioUnitario) {}

int DetalleOrden::getIdRepuesto() const { return idRepuesto; }
int DetalleOrden::getCantidad() const { return cantidad; }
float DetalleOrden::getPrecioUnitario() const { return precioUnitario; }

bool DetalleOrden::sumarCantidad(int unidades) {
    if (unidades <= 0) return false;
    cantidad += unidades;
    return true;
}

float DetalleOrden::calcularTotal() const {
    return cantidad * precioUnitario;
}

bool DetalleOrden::estaCompleto() const {
    return idRepuesto >= 1 && cantidad >= 1 && precioUnitario > 0;
}

int DetalleOrden::tamano() {
    return (int)sizeof(DetalleOrden);
}
