#ifndef OPERACIONES_MECANICOS_HPP
#define OPERACIONES_MECANICOS_HPP

// OperacionesMecanicos.hpp
// Reglas de mecanicos que involucran varios registros: cedula unica (entre
// TODOS, incluso los de baja) y no dar de baja con ordenes ABIERTAS.
// "Eliminado" en un mecanico significa "dado de baja".

#include "Mecanico.hpp"                 // FilaMecanico guarda un Mecanico completo
#include "../utilidades/Resultado.hpp"

template <typename T> class ListaResultados;

// FilaMecanico: un renglon del listado de mecanicos. Es un struct a proposito:
// no tiene reglas que proteger, solo junta la copia del mecanico con un
// numero que calcula la operacion (sus ordenes ABIERTAS).
struct FilaMecanico {
    Mecanico mecanico;
    int ordenesAbiertas;
};

class OperacionesMecanicos {
public:
    OperacionesMecanicos() = delete;

    // registrar: ERROR_DATO_INVALIDO si !datos.estaCompleto(); ERROR_DUPLICADO
    // si la cedula ya existe en cualquier mecanico; ERROR_ARCHIVO. OK y el ID en idNuevo.
    static Resultado registrar(Mecanico datos, int& idNuevo);

    // obtenerPorId: OK; ERROR_ELIMINADO si esta de baja (igual llena destino, asi
    // las ordenes viejas pueden mostrar su nombre); ERROR_NO_EXISTE; ERROR_ARCHIVO.
    static Resultado obtenerPorId(int id, Mecanico& destino);

    // listar: todos (activos y de baja) con sus ordenes ABIERTAS. Hasta MAX_RESULTADOS.
    static Resultado listar(ListaResultados<FilaMecanico>& resultado);

    // darDeBaja: borrado logico, solo si no tiene ordenes ABIERTAS. Sus ordenes
    // cerradas y anuladas no se tocan.
    // OK; ERROR_TIENE_ORDENES y cuantas en ordenesAbiertas; ERROR_ELIMINADO si ya
    // estaba de baja; ERROR_NO_EXISTE; ERROR_ARCHIVO.
    static Resultado darDeBaja(int id, int& ordenesAbiertas);

private:
    // cedulaRegistrada: en "existe" deja true si algun mecanico ya tiene esa cedula.
    static Resultado cedulaRegistrada(const char* cedula, bool& existe);
};

#endif
