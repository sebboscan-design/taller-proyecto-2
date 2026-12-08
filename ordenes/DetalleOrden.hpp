#ifndef DETALLE_ORDEN_HPP
#define DETALLE_ORDEN_HPP

// DetalleOrden.hpp
// Una linea de una orden: que repuesto, cuantas unidades y a que precio.
//
// No vive en su propio archivo: OrdenServicio trae 15 de estas adentro (es el
// diseno del detalle del Proyecto 2). Por eso tambien tiene que ser
// trivialmente copiable y medir 12 bytes: si cambiara, cambiaria el tamano de
// la orden y ordenes.bin dejaria de leerse bien.

#include <type_traits>

class DetalleOrden {
public:
    // Constructor por defecto: linea vacia (todo en cero).
    DetalleOrden();

    // Constructor con los datos principales.
    DetalleOrden(int idRepuesto, int cantidad, float precioUnitario);

    // Getters
    int getIdRepuesto() const;
    int getCantidad() const;
    float getPrecioUnitario() const;

    // sumarCantidad: suma unidades a la linea (repuesto repetido). false si <= 0.
    // Es el unico "setter": el repuesto no cambia (seria otra linea) y el precio
    // tampoco, porque es el precio HISTORICO del momento en que se agrego.
    bool sumarCantidad(int unidades);

    // calcularTotal: cantidad * precioUnitario.
    float calcularTotal() const;

    // estaCompleto: idRepuesto >= 1, cantidad >= 1 y precio > 0.
    bool estaCompleto() const;

    // tamano: bytes que ocupa (12).
    static int tamano();

private:
    int idRepuesto;
    int cantidad;
    float precioUnitario; // copia del precio del repuesto cuando se agrego
};

// 3 campos de 4 bytes = 12, sin relleno
static_assert(sizeof(DetalleOrden) == 12, "DetalleOrden debe medir 12 bytes, como en el Proyecto 2");
static_assert(std::is_trivially_copyable<DetalleOrden>::value, "DetalleOrden debe poder escribirse byte a byte");

#endif
