#ifndef OPERACIONES_TALLER_HPP
#define OPERACIONES_TALLER_HPP

// OperacionesTaller.hpp
// Lo que hace el programa al arrancar y los datos del taller (taller.bin).
// No usa cin/cout: devuelve Resultado y la Interfaz decide el mensaje.

#include "../utilidades/Resultado.hpp"

class Taller; // solo se usa por referencia: alcanza con la declaracion anticipada

class OperacionesTaller {
public:
    OperacionesTaller() = delete;

    // prepararArchivos: crea la carpeta datos/ y los cuatro .bin que falten,
    // cada uno con su header inicial. Los que ya existen (los del Proyecto 2)
    // no se tocan. OK o ERROR_ARCHIVO.
    static Resultado prepararArchivos();

    // tallerRegistrado: true si ya existe taller.bin (no es el primer arranque).
    static bool tallerRegistrado();

    // registrar: crea taller.bin. ERROR_DATO_INVALIDO si nombre o RIF estan vacios.
    static Resultado registrar(Taller datos);

    // obtener: lee taller.bin en destino. OK o ERROR_ARCHIVO.
    static Resultado obtener(Taller& destino);

    // archivoConError: ruta del ultimo archivo que no se pudo abrir, para que
    // la Interfaz diga cual fallo sin tener que hablar con el GestorArchivos.
    static const char* archivoConError();
};

#endif
