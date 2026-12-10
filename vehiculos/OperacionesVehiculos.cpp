#include "OperacionesVehiculos.hpp"
#include "Vehiculo.hpp"
#include "../ordenes/OperacionesOrdenes.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../persistencia/Rutas.hpp"
#include "../utilidades/ListaResultados.hpp"
#include "../utilidades/Formatos.hpp"
#include <cstring>

Resultado OperacionesVehiculos::registrar(Vehiculo datos, int& idNuevo) {
    // nivel 1 y 2: forma y sentido de cada dato (lo sabe el propio vehiculo)
    if (!datos.estaCompleto()) return ERROR_DATO_INVALIDO;

    // nivel 3: contra los demas registros. La placa de un eliminado si se reusa
    Vehiculo existente;
    Resultado busqueda = obtenerPorPlaca(datos.getPlaca(), existente);
    if (busqueda == OK) return ERROR_DUPLICADO;
    if (busqueda == ERROR_ARCHIVO) return ERROR_ARCHIVO;

    if (!GestorArchivos::guardar(RUTA_VEHICULOS, datos)) return ERROR_ARCHIVO;
    idNuevo = datos.getId();
    return OK;
}

Resultado OperacionesVehiculos::obtenerPorId(int id, Vehiculo& destino) {
    ResultadoArchivo lectura = GestorArchivos::leerPorId(RUTA_VEHICULOS, id, destino);
    if (lectura == ARCHIVO_ERROR) return ERROR_ARCHIVO;
    if (lectura == ARCHIVO_ID_NO_EXISTE) return ERROR_NO_EXISTE;
    if (destino.estaEliminado()) return ERROR_ELIMINADO;
    return OK;
}

Resultado OperacionesVehiculos::obtenerPorPlaca(const char* placa, Vehiculo& destino) {
    char buscada[Vehiculo::TAM_PLACA];
    Formatos::copiarTexto(buscada, placa, Vehiculo::TAM_PLACA);
    Formatos::convertirAMayusculas(buscada);

    // aqui si hay que recorrer, pero con un solo vehiculo en memoria a la vez
    bool encontrado = false;
    bool leido = GestorArchivos::recorrer<Vehiculo>(RUTA_VEHICULOS, [&](const Vehiculo& actual) {
        if (!actual.estaEliminado() && strcmp(actual.getPlaca(), buscada) == 0) {
            destino = actual;
            encontrado = true;
            return false; // ya esta, no hace falta seguir leyendo
        }
        return true;
    });
    if (!leido) return ERROR_ARCHIVO;
    return encontrado ? OK : ERROR_NO_EXISTE;
}

Resultado OperacionesVehiculos::juntar(const char* textoPropietario, ListaResultados<Vehiculo>& resultado) {
    resultado.limpiar();
    bool leido = GestorArchivos::recorrer<Vehiculo>(RUTA_VEHICULOS, [&](const Vehiculo& actual) {
        if (actual.estaEliminado()) return true;
        if (!Formatos::contieneSinMayusculas(actual.getNombrePropietario(), textoPropietario)) return true;
        return resultado.agregar(actual); // false cuando la lista se lleno
    });
    return leido ? OK : ERROR_ARCHIVO;
}

Resultado OperacionesVehiculos::buscarPorPropietario(const char* texto, ListaResultados<Vehiculo>& resultado) {
    return juntar(texto, resultado);
}

Resultado OperacionesVehiculos::listar(ListaResultados<Vehiculo>& resultado) {
    return juntar("", resultado);
}

Resultado OperacionesVehiculos::actualizar(int id, const char* marca, const char* modelo, int anio,
                                           const char* nombrePropietario, const char* cedulaPropietario,
                                           const char* telefonoPropietario) {
    Vehiculo actual;
    Resultado lectura = obtenerPorId(id, actual);
    if (lectura != OK) return lectura;

    // se prueban todos los cambios en una copia. Si un setter rechaza, la copia
    // se descarta y en disco queda el vehiculo como estaba
    Vehiculo cambiado = actual;
    bool todoValido = cambiado.setMarca(marca);
    todoValido = cambiado.setModelo(modelo) && todoValido;
    todoValido = cambiado.setAnio(anio) && todoValido;
    todoValido = cambiado.setNombrePropietario(nombrePropietario) && todoValido;
    todoValido = cambiado.setCedulaPropietario(cedulaPropietario) && todoValido;
    todoValido = cambiado.setTelefonoPropietario(telefonoPropietario) && todoValido;
    if (!todoValido) return ERROR_DATO_INVALIDO;

    if (!GestorArchivos::sobrescribir(RUTA_VEHICULOS, cambiado)) return ERROR_ARCHIVO;
    return OK;
}

Resultado OperacionesVehiculos::eliminar(int id, int& ordenesEncontradas) {
    Vehiculo actual;
    Resultado lectura = obtenerPorId(id, actual);
    if (lectura != OK) return lectura;

    // no se puede si tiene ordenes en cualquier estado
    int ordenes = OperacionesOrdenes::contarDeVehiculo(id);
    if (ordenes < 0) return ERROR_ARCHIVO;
    if (ordenes > 0) {
        ordenesEncontradas = ordenes;
        return ERROR_TIENE_ORDENES;
    }

    if (!GestorArchivos::marcarEliminado<Vehiculo>(RUTA_VEHICULOS, id)) return ERROR_ARCHIVO;
    return OK;
}

long OperacionesVehiculos::posicionEnArchivo(int id) {
    return GestorArchivos::posicion<Vehiculo>(id);
}

int OperacionesVehiculos::tamanoHeader() {
    return GestorArchivos::tamanoHeader();
}
