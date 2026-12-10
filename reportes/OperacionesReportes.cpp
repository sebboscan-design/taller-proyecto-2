#include "OperacionesReportes.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include "../vehiculos/OperacionesVehiculos.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../ordenes/OperacionesOrdenes.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../persistencia/Rutas.hpp"
#include "../utilidades/ListaResultados.hpp"

// ---------------- TopRepuestos ----------------

TopRepuestos::TopRepuestos() : cantidad(0) {}

bool TopRepuestos::entra(int unidades) const {
    // si el top esta lleno y este no le gana al ultimo, no entra
    return cantidad < TOP_REPUESTOS || unidades > filas[TOP_REPUESTOS - 1].unidades;
}

void TopRepuestos::insertar(const Repuesto& repuesto, int unidades) {
    if (!entra(unidades)) return;

    // se busca su lugar desde abajo y se corren los de abajo (insertar en lista ordenada)
    int lugar = cantidad < TOP_REPUESTOS ? cantidad : TOP_REPUESTOS - 1;
    while (lugar > 0 && filas[lugar - 1].unidades < unidades) {
        if (lugar < TOP_REPUESTOS) filas[lugar] = filas[lugar - 1];
        lugar--;
    }
    filas[lugar].repuesto = repuesto;
    filas[lugar].unidades = unidades;
    if (cantidad < TOP_REPUESTOS) cantidad++;
}

int TopRepuestos::getCantidad() const { return cantidad; }

const FilaTopRepuesto& TopRepuestos::obtener(int posicion) const { return filas[posicion]; }

// ---------------- Reportes ----------------

Resultado OperacionesReportes::historialVehiculo(const char* placa, Vehiculo& vehiculo,
                                                 ListaResultados<OrdenServicio>& ordenes,
                                                 float& totalFacturado) {
    Resultado busqueda = OperacionesVehiculos::obtenerPorPlaca(placa, vehiculo);
    if (busqueda != OK) return busqueda;

    Resultado lista = OperacionesOrdenes::listarPorVehiculo(vehiculo.getId(), ordenes);
    if (lista != OK) return lista;

    // el total se saca recorriendo TODAS sus ordenes, no solo las de la lista
    totalFacturado = 0;
    int idVehiculo = vehiculo.getId();
    bool leido = GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& orden) {
        if (orden.getIdVehiculo() == idVehiculo && orden.estaCerrada()) {
            totalFacturado += orden.calcularTotal();
        }
        return true;
    });
    return leido ? OK : ERROR_ARCHIVO;
}

int OperacionesReportes::unidadesConsumidas(int idRepuesto) {
    int unidades = 0;
    bool leido = GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& orden) {
        if (orden.estaCerrada()) unidades += orden.unidadesDeRepuesto(idRepuesto);
        return true;
    });
    return leido ? unidades : -1;
}

Resultado OperacionesReportes::repuestosMasUtilizados(TopRepuestos& top) {
    top = TopRepuestos();
    Resultado estado = OK;

    // por cada repuesto (tambien los eliminados: se usaron en ordenes viejas) se
    // cuentan sus unidades y se mete en el top si le toca
    bool leido = GestorArchivos::recorrer<Repuesto>(RUTA_REPUESTOS, [&](const Repuesto& repuesto) {
        int unidades = unidadesConsumidas(repuesto.getId());
        if (unidades < 0) {
            estado = ERROR_ARCHIVO;
            return false;
        }
        if (unidades > 0) top.insertar(repuesto, unidades);
        return true;
    });
    if (!leido) return ERROR_ARCHIVO;
    return estado;
}

Resultado OperacionesReportes::facturacionPorMecanico(ListaResultados<FilaFacturacion>& resultado) {
    resultado.limpiar();
    Resultado estado = OK;

    bool leido = GestorArchivos::recorrer<Mecanico>(RUTA_MECANICOS, [&](const Mecanico& mecanico) {
        FilaFacturacion fila;
        fila.mecanico = mecanico;
        fila.ordenesCerradas = 0;
        fila.manoObra = 0;
        fila.repuestos = 0;

        // solo cuentan las CERRADAS: las abiertas no se han cobrado y las anuladas no valen
        bool ordenesLeidas = GestorArchivos::recorrer<OrdenServicio>(RUTA_ORDENES, [&](const OrdenServicio& orden) {
            if (orden.getIdMecanico() != mecanico.getId() || !orden.estaCerrada()) return true;
            fila.ordenesCerradas++;
            fila.manoObra += orden.getManoObra();
            fila.repuestos += orden.calcularSubtotalRepuestos();
            return true;
        });
        if (!ordenesLeidas) {
            estado = ERROR_ARCHIVO;
            return false;
        }
        return resultado.agregar(fila);
    });
    if (!leido) return ERROR_ARCHIVO;
    return estado;
}
