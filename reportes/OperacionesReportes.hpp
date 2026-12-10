#ifndef OPERACIONES_REPORTES_HPP
#define OPERACIONES_REPORTES_HPP

// OperacionesReportes.hpp
// Los tres reportes. Son consultas de solo lectura que cruzan tres dominios
// (vehiculos, mecanicos, repuestos contra ordenes); por eso tienen su propia
// carpeta en vez de inflar OperacionesOrdenes. Todos leen los archivos un
// registro a la vez y no escriben nada.

#include "../repuestos/Repuesto.hpp"    // FilaTopRepuesto guarda un Repuesto completo
#include "../mecanicos/Mecanico.hpp"    // FilaFacturacion guarda un Mecanico completo
#include "../utilidades/Resultado.hpp"

class Vehiculo;
class OrdenServicio;
template <typename T> class ListaResultados;

// Cuantos repuestos muestra el reporte 2 (lo pide el enunciado: "top 10")
const int TOP_REPUESTOS = 10;

// Una fila del reporte 2. Struct: solo junta datos que calcula la operacion.
struct FilaTopRepuesto {
    Repuesto repuesto;
    int unidades; // unidades consumidas en ordenes CERRADAS
};

// TopRepuestos: los 10 con mas unidades, siempre ordenados de mayor a menor.
// Es clase porque tiene una regla propia: insertar en su lugar y sacar al ultimo.
class TopRepuestos {
public:
    TopRepuestos();

    // entra: true si un repuesto con esas unidades entraria al top.
    bool entra(int unidades) const;

    // insertar: lo pone en su lugar corriendo los de abajo (si el top esta
    // lleno, el ultimo sale). Con empate queda despues de los que ya estaban,
    // asi a igual cantidad manda el ID mas bajo (igual que en el P2).
    void insertar(const Repuesto& repuesto, int unidades);

    int getCantidad() const;
    const FilaTopRepuesto& obtener(int posicion) const;

private:
    FilaTopRepuesto filas[TOP_REPUESTOS];
    int cantidad;
};

// Una fila del reporte 3
struct FilaFacturacion {
    Mecanico mecanico;
    int ordenesCerradas;
    float manoObra;  // suma de mano de obra de sus ordenes CERRADAS
    float repuestos; // suma de repuestos de esas mismas ordenes
};

class OperacionesReportes {
public:
    OperacionesReportes() = delete;

    // historialVehiculo (reporte 1): el vehiculo activo con esa placa, sus
    // ordenes (hasta MAX_RESULTADOS) y en totalFacturado la suma de TODAS sus
    // ordenes CERRADAS (no solo las que cupieron en la lista).
    // OK, ERROR_NO_EXISTE o ERROR_ARCHIVO.
    static Resultado historialVehiculo(const char* placa, Vehiculo& vehiculo,
                                       ListaResultados<OrdenServicio>& ordenes, float& totalFacturado);

    // repuestosMasUtilizados (reporte 2): en memoria solo esta el top, nunca
    // todos los repuestos. OK o ERROR_ARCHIVO.
    static Resultado repuestosMasUtilizados(TopRepuestos& top);

    // facturacionPorMecanico (reporte 3): por cada mecanico (activos y de baja)
    // sus ordenes CERRADAS, mano de obra y repuestos. OK o ERROR_ARCHIVO.
    static Resultado facturacionPorMecanico(ListaResultados<FilaFacturacion>& resultado);

private:
    // unidades de ese repuesto en todas las ordenes CERRADAS. -1 si falla.
    static int unidadesConsumidas(int idRepuesto);
};

#endif
