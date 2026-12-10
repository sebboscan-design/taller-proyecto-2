#include "OperacionesRepuestos.hpp"
#include "Repuesto.hpp"
#include "../ordenes/OperacionesOrdenes.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../persistencia/Rutas.hpp"
#include "../utilidades/ListaResultados.hpp"
#include "../utilidades/Formatos.hpp"
#include <cstring>

Resultado OperacionesRepuestos::registrar(Repuesto datos, int& idNuevo) {
    // si no esta completo se rechaza aqui, ANTES de abrir cualquier archivo
    if (!datos.estaCompleto()) return ERROR_DATO_INVALIDO;

    Repuesto existente;
    Resultado busqueda = obtenerPorCodigo(datos.getCodigo(), existente);
    if (busqueda == OK) return ERROR_DUPLICADO;
    if (busqueda == ERROR_ARCHIVO) return ERROR_ARCHIVO;

    if (!GestorArchivos::guardar(RUTA_REPUESTOS, datos)) return ERROR_ARCHIVO;
    idNuevo = datos.getId();
    return OK;
}

Resultado OperacionesRepuestos::obtenerPorId(int id, Repuesto& destino) {
    ResultadoArchivo lectura = GestorArchivos::leerPorId(RUTA_REPUESTOS, id, destino);
    if (lectura == ARCHIVO_ERROR) return ERROR_ARCHIVO;
    if (lectura == ARCHIVO_ID_NO_EXISTE) return ERROR_NO_EXISTE;
    if (destino.estaEliminado()) return ERROR_ELIMINADO;
    return OK;
}

Resultado OperacionesRepuestos::obtenerPorCodigo(const char* codigo, Repuesto& destino) {
    char buscado[Repuesto::TAM_CODIGO];
    Formatos::copiarTexto(buscado, codigo, Repuesto::TAM_CODIGO);
    Formatos::convertirAMayusculas(buscado);

    bool encontrado = false;
    bool leido = GestorArchivos::recorrer<Repuesto>(RUTA_REPUESTOS, [&](const Repuesto& actual) {
        if (!actual.estaEliminado() && strcmp(actual.getCodigo(), buscado) == 0) {
            destino = actual;
            encontrado = true;
            return false;
        }
        return true;
    });
    if (!leido) return ERROR_ARCHIVO;
    return encontrado ? OK : ERROR_NO_EXISTE;
}

Resultado OperacionesRepuestos::juntar(const char* texto, ListaResultados<Repuesto>& resultado) {
    resultado.limpiar();
    bool leido = GestorArchivos::recorrer<Repuesto>(RUTA_REPUESTOS, [&](const Repuesto& actual) {
        if (actual.estaEliminado()) return true;
        if (!Formatos::contieneSinMayusculas(actual.getCodigo(), texto) &&
            !Formatos::contieneSinMayusculas(actual.getNombre(), texto)) {
            return true;
        }
        return resultado.agregar(actual);
    });
    return leido ? OK : ERROR_ARCHIVO;
}

Resultado OperacionesRepuestos::buscar(const char* texto, ListaResultados<Repuesto>& resultado) {
    return juntar(texto, resultado);
}

Resultado OperacionesRepuestos::listar(ListaResultados<Repuesto>& resultado) {
    return juntar("", resultado);
}

Resultado OperacionesRepuestos::registrarEntrada(int idRepuesto, int cantidad) {
    Repuesto actual;
    Resultado lectura = obtenerPorId(idRepuesto, actual);
    if (lectura != OK) return lectura;

    if (!actual.aumentarStock(cantidad)) return ERROR_DATO_INVALIDO;
    if (!GestorArchivos::sobrescribir(RUTA_REPUESTOS, actual)) return ERROR_ARCHIVO;
    return OK;
}

Resultado OperacionesRepuestos::cambiarPrecio(int idRepuesto, float nuevoPrecio) {
    Repuesto actual;
    Resultado lectura = obtenerPorId(idRepuesto, actual);
    if (lectura != OK) return lectura;

    // las ordenes guardan su propio precioUnitario, asi que no se enteran de esto
    if (!actual.setPrecio(nuevoPrecio)) return ERROR_DATO_INVALIDO;
    if (!GestorArchivos::sobrescribir(RUTA_REPUESTOS, actual)) return ERROR_ARCHIVO;
    return OK;
}

Resultado OperacionesRepuestos::eliminar(int idRepuesto) {
    Repuesto actual;
    Resultado lectura = obtenerPorId(idRepuesto, actual);
    if (lectura != OK) return lectura;

    int usos = OperacionesOrdenes::contarConRepuesto(idRepuesto);
    if (usos < 0) return ERROR_ARCHIVO;
    if (usos > 0) return ERROR_EN_USO;

    if (!GestorArchivos::marcarEliminado<Repuesto>(RUTA_REPUESTOS, idRepuesto)) return ERROR_ARCHIVO;
    return OK;
}
