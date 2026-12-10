#ifndef OPERACIONES_VEHICULOS_HPP
#define OPERACIONES_VEHICULOS_HPP

// OperacionesVehiculos.hpp
// Reglas de vehiculos que involucran VARIOS registros o archivos (tercer nivel
// de validacion): placa unica entre los activos, no eliminar si tiene ordenes,
// busquedas que recorren el archivo. Lee y escribe solo con GestorArchivos.
// No usa cin/cout ni calcula offsets (eso lo hace el gestor).
//
// Ninguna devuelve un puntero a un vehiculo: los datos viven en disco, asi
// que las que leen dejan una COPIA en "destino" y el Resultado dice si se pudo.

#include "../utilidades/Resultado.hpp"

class Vehiculo;                                   // solo por referencia
template <typename T> class ListaResultados;     // solo por referencia

class OperacionesVehiculos {
public:
    OperacionesVehiculos() = delete;

    // registrar: guarda un vehiculo nuevo al final del archivo.
    // ERROR_DATO_INVALIDO si !datos.estaCompleto(); ERROR_DUPLICADO si otra
    // placa ACTIVA es igual (la de un eliminado se puede reusar); ERROR_ARCHIVO.
    // OK y el ID asignado en idNuevo.
    static Resultado registrar(Vehiculo datos, int& idNuevo);

    // obtenerPorId: por calculo de posicion, sin recorrer.
    // OK; ERROR_ELIMINADO (igual llena destino para poder mostrar su placa);
    // ERROR_NO_EXISTE si nunca hubo ese ID; ERROR_ARCHIVO.
    static Resultado obtenerPorId(int id, Vehiculo& destino);

    // obtenerPorPlaca: busca esa placa entre los activos (sin importar mayusculas).
    // OK; ERROR_NO_EXISTE; ERROR_ARCHIVO.
    static Resultado obtenerPorPlaca(const char* placa, Vehiculo& destino);

    // buscarPorPropietario: activos cuyo propietario contiene "texto" (parcial,
    // sin mayusculas), hasta MAX_RESULTADOS. OK (aunque no haya) o ERROR_ARCHIVO.
    static Resultado buscarPorPropietario(const char* texto, ListaResultados<Vehiculo>& resultado);

    // listar: todos los activos, hasta MAX_RESULTADOS.
    static Resultado listar(ListaResultados<Vehiculo>& resultado);

    // actualizar: cambia marca, modelo, anio y datos del propietario. Aplica los
    // setters sobre una copia: si alguno rechaza, devuelve ERROR_DATO_INVALIDO y
    // no se escribe nada. La placa y el kilometraje no se cambian aqui.
    // OK, ERROR_NO_EXISTE, ERROR_ELIMINADO, ERROR_DATO_INVALIDO o ERROR_ARCHIVO.
    static Resultado actualizar(int id, const char* marca, const char* modelo, int anio,
                                const char* nombrePropietario, const char* cedulaPropietario,
                                const char* telefonoPropietario);

    // eliminar: borrado logico, solo si no tiene ninguna orden en ningun estado.
    // OK; ERROR_TIENE_ORDENES y cuantas en ordenesEncontradas;
    // ERROR_NO_EXISTE, ERROR_ELIMINADO o ERROR_ARCHIVO.
    static Resultado eliminar(int id, int& ordenesEncontradas);

    // posicionEnArchivo / tamanoHeader: para el mensaje de depuracion de la
    // busqueda por ID (16 + (id - 1) * 288). La Interfaz no conoce al gestor.
    static long posicionEnArchivo(int id);
    static int tamanoHeader();

private:
    // Recorre los activos y junta los que cumplan el filtro (texto vacio = todos)
    static Resultado juntar(const char* textoPropietario, ListaResultados<Vehiculo>& resultado);
};

#endif
