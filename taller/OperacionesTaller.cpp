#include "OperacionesTaller.hpp"
#include "Taller.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../persistencia/Rutas.hpp"

Resultado OperacionesTaller::prepararArchivos() {
    if (!GestorArchivos::crearCarpeta(RUTA_DATOS)) {
        GestorArchivos::anotarError(RUTA_DATOS);
        return ERROR_ARCHIVO;
    }
    const char* rutas[] = {RUTA_VEHICULOS, RUTA_MECANICOS, RUTA_REPUESTOS, RUTA_ORDENES};
    for (int i = 0; i < 4; i++) {
        if (!GestorArchivos::inicializar(rutas[i])) return ERROR_ARCHIVO;
    }
    return OK;
}

bool OperacionesTaller::tallerRegistrado() {
    return GestorArchivos::existe(RUTA_TALLER);
}

Resultado OperacionesTaller::registrar(Taller datos) {
    if (!datos.estaCompleto()) return ERROR_DATO_INVALIDO;
    if (!GestorArchivos::crearUnico(RUTA_TALLER, datos)) return ERROR_ARCHIVO;
    return OK;
}

Resultado OperacionesTaller::obtener(Taller& destino) {
    if (!GestorArchivos::leerUnico(RUTA_TALLER, destino)) return ERROR_ARCHIVO;
    return OK;
}

const char* OperacionesTaller::archivoConError() {
    return GestorArchivos::ultimoArchivoConError();
}
