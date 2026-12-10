#ifndef OPERACIONES_REPUESTOS_HPP
#define OPERACIONES_REPUESTOS_HPP

// OperacionesRepuestos.hpp
// Reglas del inventario que involucran varios registros: codigo unico entre
// los activos y no eliminar un repuesto que sale en alguna orden.

#include "../utilidades/Resultado.hpp"

class Repuesto;
template <typename T> class ListaResultados;

class OperacionesRepuestos {
public:
    OperacionesRepuestos() = delete;

    // registrar: ERROR_DATO_INVALIDO si !datos.estaCompleto() (por ejemplo
    // precio 0: se rechaza sin escribir nada en disco); ERROR_DUPLICADO si otro
    // repuesto ACTIVO tiene ese codigo; ERROR_ARCHIVO. OK y el ID en idNuevo.
    static Resultado registrar(Repuesto datos, int& idNuevo);

    // obtenerPorId: OK; ERROR_ELIMINADO (igual llena destino, para que las
    // ordenes viejas muestren su nombre); ERROR_NO_EXISTE; ERROR_ARCHIVO.
    static Resultado obtenerPorId(int id, Repuesto& destino);

    // obtenerPorCodigo: codigo exacto entre los activos (sin importar mayusculas).
    static Resultado obtenerPorCodigo(const char* codigo, Repuesto& destino);

    // buscar: activos cuyo codigo o nombre contiene "texto". Hasta MAX_RESULTADOS.
    static Resultado buscar(const char* texto, ListaResultados<Repuesto>& resultado);

    // listar: todos los activos. Hasta MAX_RESULTADOS.
    static Resultado listar(ListaResultados<Repuesto>& resultado);

    // registrarEntrada: suma "cantidad" al stock (llego mercancia).
    // OK; ERROR_DATO_INVALIDO si cantidad <= 0; ERROR_NO_EXISTE, ERROR_ELIMINADO, ERROR_ARCHIVO.
    static Resultado registrarEntrada(int idRepuesto, int cantidad);

    // cambiarPrecio: cambia el precio actual. Las ordenes ya hechas no cambian
    // porque cada linea guarda su propio precio.
    // OK; ERROR_DATO_INVALIDO si <= 0; ERROR_NO_EXISTE, ERROR_ELIMINADO, ERROR_ARCHIVO.
    static Resultado cambiarPrecio(int idRepuesto, float nuevoPrecio);

    // eliminar: borrado logico, solo si no aparece en ninguna orden.
    // OK; ERROR_EN_USO; ERROR_NO_EXISTE, ERROR_ELIMINADO, ERROR_ARCHIVO.
    static Resultado eliminar(int idRepuesto);

private:
    static Resultado juntar(const char* texto, ListaResultados<Repuesto>& resultado);
};

#endif
