#include "OperacionesMecanicos.hpp"
#include "../ordenes/OperacionesOrdenes.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../persistencia/Rutas.hpp"
#include "../utilidades/ListaResultados.hpp"
#include <cstring>

Resultado OperacionesMecanicos::cedulaRegistrada(const char* cedula, bool& existe) {
    existe = false;
    bool leido = GestorArchivos::recorrer<Mecanico>(RUTA_MECANICOS, [&](const Mecanico& actual) {
        if (strcmp(actual.getCedula(), cedula) == 0) {
            existe = true;
            return false;
        }
        return true;
    });
    return leido ? OK : ERROR_ARCHIVO;
}

Resultado OperacionesMecanicos::registrar(Mecanico datos, int& idNuevo) {
    if (!datos.estaCompleto()) return ERROR_DATO_INVALIDO;

    bool repetida;
    if (cedulaRegistrada(datos.getCedula(), repetida) != OK) return ERROR_ARCHIVO;
    if (repetida) return ERROR_DUPLICADO;

    if (!GestorArchivos::guardar(RUTA_MECANICOS, datos)) return ERROR_ARCHIVO;
    idNuevo = datos.getId();
    return OK;
}

Resultado OperacionesMecanicos::obtenerPorId(int id, Mecanico& destino) {
    ResultadoArchivo lectura = GestorArchivos::leerPorId(RUTA_MECANICOS, id, destino);
    if (lectura == ARCHIVO_ERROR) return ERROR_ARCHIVO;
    if (lectura == ARCHIVO_ID_NO_EXISTE) return ERROR_NO_EXISTE;
    if (destino.estaEliminado()) return ERROR_ELIMINADO;
    return OK;
}

Resultado OperacionesMecanicos::listar(ListaResultados<FilaMecanico>& resultado) {
    resultado.limpiar();
    Resultado estado = OK;
    bool leido = GestorArchivos::recorrer<Mecanico>(RUTA_MECANICOS, [&](const Mecanico& actual) {
        int abiertas = OperacionesOrdenes::contarAbiertasDeMecanico(actual.getId());
        if (abiertas < 0) {
            estado = ERROR_ARCHIVO;
            return false;
        }
        FilaMecanico fila;
        fila.mecanico = actual;
        fila.ordenesAbiertas = abiertas;
        return resultado.agregar(fila);
    });
    if (!leido) return ERROR_ARCHIVO;
    return estado;
}

Resultado OperacionesMecanicos::darDeBaja(int id, int& ordenesAbiertas) {
    Mecanico actual;
    Resultado lectura = obtenerPorId(id, actual);
    if (lectura != OK) return lectura; // incluye ERROR_ELIMINADO si ya estaba de baja

    int abiertas = OperacionesOrdenes::contarAbiertasDeMecanico(id);
    if (abiertas < 0) return ERROR_ARCHIVO;
    if (abiertas > 0) {
        ordenesAbiertas = abiertas;
        return ERROR_TIENE_ORDENES;
    }

    if (!GestorArchivos::marcarEliminado<Mecanico>(RUTA_MECANICOS, id)) return ERROR_ARCHIVO;
    return OK;
}
