#ifndef ARCHIVO_HEADER_HPP
#define ARCHIVO_HEADER_HPP

// ArchivoHeader.hpp
// Los primeros 16 bytes de vehiculos.bin, mecanicos.bin, repuestos.bin y
// ordenes.bin. Los registros empiezan justo despues.
//
// Se queda como struct (no como clase): no es una entidad del taller sino la
// contabilidad interna del GestorArchivos, que es el unico que lo escribe.
// Igual se protege con los mismos dos static_assert que las entidades, porque
// tambien se escribe byte a byte y tiene que medir lo mismo que en el Proyecto 2.

#include <type_traits>

struct ArchivoHeader {
    int cantidadRegistros; // registros escritos en total (incluye los eliminados)
    int proximoID;         // ID que le toca al proximo registro nuevo
    int registrosActivos;  // registros con eliminado == false
    int version;           // version del formato del archivo (empieza en 1)
};

// 4 int de 4 bytes = 16 bytes, sin relleno
static_assert(sizeof(ArchivoHeader) == 16,
              "ArchivoHeader debe medir 16 bytes, como en el Proyecto 2");
static_assert(std::is_trivially_copyable<ArchivoHeader>::value,
              "ArchivoHeader debe poder escribirse byte a byte");

#endif
