#ifndef OPERACIONES_ORDENES_HPP
#define OPERACIONES_ORDENES_HPP

// OperacionesOrdenes.hpp
// Las operaciones compuestas de las ordenes: abrir, agregar y quitar
// repuestos, cerrar y anular. Usan el GestorArchivos varias veces (ordenes.bin,
// repuestos.bin, vehiculos.bin) y por eso son reglas de negocio, no persistencia.
//
// Garantia (la misma del Proyecto 2): TODAS las validaciones se hacen antes de
// la primera escritura; si algo falla no se escribe nada. El orden de las
// escrituras esta elegido para que, si el programa se corta entre una y otra,
// el stock nunca quede MAS ALTO de lo real (ver README_V2).
//
// Las reglas de las lineas en si (acumular, quitar, limite, totales) NO estan
// aqui: estan en OrdenServicio. Aqui solo se combinan con los otros registros.

#include "../utilidades/Resultado.hpp"

class OrdenServicio;
template <typename T> class ListaResultados;

class OperacionesOrdenes {
public:
    OperacionesOrdenes() = delete;

    // Ordenes ABIERTAS que puede tener un mecanico al mismo tiempo (regla del
    // enunciado). Esta aqui y no en Mecanico porque contar sus ordenes obliga a
    // leer OTROS registros (ordenes.bin).
    static const int MAX_ABIERTAS_POR_MECANICO = 3;

    // abrir: orden ABIERTA para un vehiculo activo sin otra ABIERTA, con un
    // mecanico activo con menos de 3 ABIERTAS y km de ingreso >= km del vehiculo.
    // Escribe: 1) la orden  2) el km nuevo del vehiculo.
    // OK y el numero en idNuevaOrden; ERROR_VEHICULO_NO_DISPONIBLE,
    // ERROR_MECANICO_NO_EXISTE, ERROR_MECANICO_DE_BAJA, ERROR_DATO_INVALIDO (falla
    // vacia), ERROR_VEHICULO_CON_ORDEN_ABIERTA, ERROR_MECANICO_SIN_CUPO,
    // ERROR_KILOMETRAJE_MENOR o ERROR_ARCHIVO.
    static Resultado abrir(int idVehiculo, int idMecanico, int kilometrajeIngreso,
                           const char* descripcionFalla, int& idNuevaOrden);

    // agregarRepuesto: "cantidad" unidades a una orden ABIERTA.
    // Escribe: 1) el stock (baja)  2) la orden con la linea.
    // OK; ERROR_NO_EXISTE, ERROR_ESTADO_INVALIDO, ERROR_ELIMINADO (repuesto),
    // ERROR_DATO_INVALIDO, ERROR_STOCK_INSUFICIENTE, ERROR_LIMITE_LINEAS, ERROR_ARCHIVO.
    static Resultado agregarRepuesto(int idOrden, int idRepuesto, int cantidad);

    // quitarRepuesto: quita la linea de ese repuesto y devuelve sus unidades.
    // Escribe: 1) la orden sin la linea  2) el stock (sube).
    // OK; ERROR_NO_EXISTE, ERROR_ESTADO_INVALIDO, ERROR_REPUESTO_NO_ESTA, ERROR_ARCHIVO.
    static Resultado quitarRepuesto(int idOrden, int idRepuesto);

    // cerrar: ABIERTA -> CERRADA con mano de obra y fecha de hoy.
    // OK; ERROR_NO_EXISTE, ERROR_ESTADO_INVALIDO, ERROR_DATO_INVALIDO,
    // ERROR_ORDEN_VACIA, ERROR_ARCHIVO.
    static Resultado cerrar(int idOrden, float manoObra);

    // anular: ABIERTA o CERRADA -> ANULADA y devuelve el stock de TODAS sus lineas.
    // Escribe: 1) la orden ANULADA  2) el stock de cada linea.
    // OK; ERROR_NO_EXISTE, ERROR_ESTADO_INVALIDO (ya anulada), ERROR_ARCHIVO.
    static Resultado anular(int idOrden);

    // obtenerPorId: la orden completa con sus lineas. OK, ERROR_NO_EXISTE o ERROR_ARCHIVO.
    static Resultado obtenerPorId(int id, OrdenServicio& destino);

    // Listados (hasta MAX_RESULTADOS). estado es "ABIERTA", "CERRADA" o "ANULADA".
    static Resultado listar(ListaResultados<OrdenServicio>& resultado);
    static Resultado listarPorEstado(const char* estado, ListaResultados<OrdenServicio>& resultado);
    static Resultado listarPorVehiculo(int idVehiculo, ListaResultados<OrdenServicio>& resultado);

    // buscarAbiertaDeVehiculo: OK y el numero en idOrden si el vehiculo tiene una
    // orden ABIERTA; ERROR_NO_EXISTE si no; ERROR_ARCHIVO.
    static Resultado buscarAbiertaDeVehiculo(int idVehiculo, int& idOrden);

    // Conteos que usan los otros modulos. -1 si falla el archivo.
    static int contarDeVehiculo(int idVehiculo);         // en cualquier estado
    static int contarAbiertasDeMecanico(int idMecanico); // solo ABIERTAS
    static int contarConRepuesto(int idRepuesto);        // ordenes con ese repuesto en una linea

private:
    // estado vacio = cualquiera; idVehiculo 0 = cualquiera
    static Resultado juntar(const char* estado, int idVehiculo, ListaResultados<OrdenServicio>& resultado);
};

#endif
