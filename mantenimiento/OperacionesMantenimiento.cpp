#include "OperacionesMantenimiento.hpp"
#include "../vehiculos/Vehiculo.hpp"
#include "../mecanicos/Mecanico.hpp"
#include "../repuestos/Repuesto.hpp"
#include "../ordenes/OrdenServicio.hpp"
#include "../persistencia/GestorArchivos.hpp"
#include "../persistencia/Rutas.hpp"
#include "../utilidades/Formatos.hpp"
#include <cstdio>

// ---------------- ReporteIntegridad ----------------

ReporteIntegridad::ReporteIntegridad()
    : vehiculosVerificados(0), mecanicosVerificados(0), repuestosVerificados(0),
      ordenesVerificadas(0), problemas(0), mensajes() {}

void ReporteIntegridad::anotarProblema(const char* mensaje) {
    if (problemas < MAX_PROBLEMAS) {
        Formatos::copiarTexto(mensajes[problemas], mensaje, LARGO_PROBLEMA);
    }
    problemas++;
}

void ReporteIntegridad::setVerificados(int vehiculos, int mecanicos, int repuestos, int ordenes) {
    vehiculosVerificados = vehiculos;
    mecanicosVerificados = mecanicos;
    repuestosVerificados = repuestos;
    ordenesVerificadas = ordenes;
}

int ReporteIntegridad::getVehiculosVerificados() const { return vehiculosVerificados; }
int ReporteIntegridad::getMecanicosVerificados() const { return mecanicosVerificados; }
int ReporteIntegridad::getRepuestosVerificados() const { return repuestosVerificados; }
int ReporteIntegridad::getOrdenesVerificadas() const { return ordenesVerificadas; }
int ReporteIntegridad::getProblemas() const { return problemas; }

int ReporteIntegridad::getMensajesGuardados() const {
    return problemas < MAX_PROBLEMAS ? problemas : MAX_PROBLEMAS;
}

const char* ReporteIntegridad::getMensaje(int posicion) const { return mensajes[posicion]; }

// ---------------- Verificacion ----------------

// Compara el header con lo que de verdad tiene el archivo. Es un template que
// solo se usa en ESTE .cpp: el compilador ve aqui mismo su cuerpo y sus cuatro
// usos, por eso no hace falta ponerlo en un .hpp.
template <typename T>
static void revisarHeader(const char* ruta, const char* nombre, int activosContados,
                          ReporteIntegridad& reporte) {
    ArchivoHeader header;
    char mensaje[LARGO_PROBLEMA];
    if (!GestorArchivos::leerHeader(ruta, header)) {
        snprintf(mensaje, LARGO_PROBLEMA, "ROTO: No se pudo leer el header de %s", nombre);
        reporte.anotarProblema(mensaje);
        return;
    }
    int reales = GestorArchivos::registrosReales<T>(ruta);
    if (header.cantidadRegistros != reales) {
        snprintf(mensaje, LARGO_PROBLEMA, "ROTO: Header de %s indica %d registros; el archivo contiene %d",
                 nombre, header.cantidadRegistros, reales);
        reporte.anotarProblema(mensaje);
    }
    if (activosContados >= 0 && header.registrosActivos != activosContados) {
        snprintf(mensaje, LARGO_PROBLEMA, "ROTO: Header de %s indica %d activos; se contaron %d",
                 nombre, header.registrosActivos, activosContados);
        reporte.anotarProblema(mensaje);
    }
}

// Cuenta los registros no eliminados leyendolos uno por uno sin el header.
// -1 si un registro no se pudo leer.
template <typename T>
static int contarActivosReales(const char* ruta, int reales) {
    int activos = 0;
    for (int i = 0; i < reales; i++) {
        T registro;
        if (!GestorArchivos::leerCrudo(ruta, i, registro)) return -1;
        if (!registro.estaEliminado()) activos++;
    }
    return activos;
}

Resultado OperacionesMantenimiento::verificarIntegridad(ReporteIntegridad& reporte) {
    reporte = ReporteIntegridad();
    char mensaje[LARGO_PROBLEMA];

    // cuantos registros hay de verdad en cada archivo (sin creerle al header)
    int vehiculosReales = GestorArchivos::registrosReales<Vehiculo>(RUTA_VEHICULOS);
    int mecanicosReales = GestorArchivos::registrosReales<Mecanico>(RUTA_MECANICOS);
    int repuestosReales = GestorArchivos::registrosReales<Repuesto>(RUTA_REPUESTOS);
    int ordenesReales = GestorArchivos::registrosReales<OrdenServicio>(RUTA_ORDENES);
    if (vehiculosReales < 0 || mecanicosReales < 0 || repuestosReales < 0 || ordenesReales < 0) {
        return ERROR_ARCHIVO;
    }

    // vehiculos y mecanicos: solo se cuentan los activos
    int activos = contarActivosReales<Vehiculo>(RUTA_VEHICULOS, vehiculosReales);
    if (activos < 0) return ERROR_ARCHIVO;
    revisarHeader<Vehiculo>(RUTA_VEHICULOS, "vehiculos.bin", activos, reporte);

    activos = contarActivosReales<Mecanico>(RUTA_MECANICOS, mecanicosReales);
    if (activos < 0) return ERROR_ARCHIVO;
    revisarHeader<Mecanico>(RUTA_MECANICOS, "mecanicos.bin", activos, reporte);

    // repuestos: activos y stock negativo
    activos = 0;
    for (int i = 0; i < repuestosReales; i++) {
        Repuesto r;
        if (!GestorArchivos::leerCrudo(RUTA_REPUESTOS, i, r)) return ERROR_ARCHIVO;
        if (!r.estaEliminado()) activos++;
        if (r.getStock() < 0) {
            snprintf(mensaje, LARGO_PROBLEMA, "ROTO: Repuesto #%d (%s) tiene stock negativo: %d",
                     r.getId(), r.getCodigo(), r.getStock());
            reporte.anotarProblema(mensaje);
        }
    }
    revisarHeader<Repuesto>(RUTA_REPUESTOS, "repuestos.bin", activos, reporte);

    // ordenes: referencias a vehiculos, mecanicos y repuestos
    activos = 0;
    for (int i = 0; i < ordenesReales; i++) {
        OrdenServicio o;
        if (!GestorArchivos::leerCrudo(RUTA_ORDENES, i, o)) return ERROR_ARCHIVO;
        if (!o.estaEliminado()) activos++;
        bool abierta = o.estaAbierta();

        // a) y b) vehiculo
        if (o.getIdVehiculo() < 1 || o.getIdVehiculo() > vehiculosReales) {
            snprintf(mensaje, LARGO_PROBLEMA, "ROTO: Orden #%d apunta al vehiculo ID %d (no existe en vehiculos.bin)",
                     o.getId(), o.getIdVehiculo());
            reporte.anotarProblema(mensaje);
        } else if (abierta) {
            Vehiculo v;
            if (!GestorArchivos::leerCrudo(RUTA_VEHICULOS, o.getIdVehiculo() - 1, v)) return ERROR_ARCHIVO;
            if (v.estaEliminado()) {
                snprintf(mensaje, LARGO_PROBLEMA, "ROTO: Orden #%d esta ABIERTA y su vehiculo %s esta eliminado",
                         o.getId(), v.getPlaca());
                reporte.anotarProblema(mensaje);
            }
        }

        // a) y b) mecanico (en cerradas/anuladas un mecanico de baja es valido)
        if (o.getIdMecanico() < 1 || o.getIdMecanico() > mecanicosReales) {
            snprintf(mensaje, LARGO_PROBLEMA, "ROTO: Orden #%d apunta al mecanico ID %d (no existe en mecanicos.bin)",
                     o.getId(), o.getIdMecanico());
            reporte.anotarProblema(mensaje);
        } else if (abierta) {
            Mecanico m;
            if (!GestorArchivos::leerCrudo(RUTA_MECANICOS, o.getIdMecanico() - 1, m)) return ERROR_ARCHIVO;
            if (m.estaEliminado()) {
                snprintf(mensaje, LARGO_PROBLEMA, "ROTO: Orden #%d esta ABIERTA y su mecanico %s esta dado de baja",
                         o.getId(), m.getNombre());
                reporte.anotarProblema(mensaje);
            }
        }

        // c) lineas del detalle
        if (o.getNumLineas() < 0 || o.getNumLineas() > OrdenServicio::MAX_LINEAS) {
            snprintf(mensaje, LARGO_PROBLEMA, "ROTO: Orden #%d dice tener %d lineas (maximo %d)",
                     o.getId(), o.getNumLineas(), OrdenServicio::MAX_LINEAS);
            reporte.anotarProblema(mensaje);
            continue;
        }
        for (int j = 0; j < o.getNumLineas(); j++) {
            int idRepuesto = o.getLinea(j).getIdRepuesto();
            if (idRepuesto < 1 || idRepuesto > repuestosReales) {
                snprintf(mensaje, LARGO_PROBLEMA, "ROTO: Orden #%d, linea %d apunta al repuesto ID %d (no existe en repuestos.bin)",
                         o.getId(), j + 1, idRepuesto);
                reporte.anotarProblema(mensaje);
            }
        }
    }
    revisarHeader<OrdenServicio>(RUTA_ORDENES, "ordenes.bin", activos, reporte);

    reporte.setVerificados(vehiculosReales, mecanicosReales, repuestosReales, ordenesReales);
    return OK;
}

Resultado OperacionesMantenimiento::crearBackup(char* rutaCreada, int tamanoRuta) {
    char marca[20];
    Formatos::marcaDeTiempo(marca, sizeof(marca));
    char carpeta[60];
    snprintf(carpeta, sizeof(carpeta), "backup_%s", marca);

    if (!GestorArchivos::crearCarpeta(carpeta)) return ERROR_ARCHIVO;

    const char* origenes[] = {RUTA_TALLER, RUTA_VEHICULOS, RUTA_MECANICOS, RUTA_REPUESTOS, RUTA_ORDENES};
    const char* nombres[] = {"taller.bin", "vehiculos.bin", "mecanicos.bin", "repuestos.bin", "ordenes.bin"};
    for (int i = 0; i < 5; i++) {
        char destino[120];
        snprintf(destino, sizeof(destino), "%s/%s", carpeta, nombres[i]);
        if (!GestorArchivos::copiarArchivo(origenes[i], destino)) return ERROR_ARCHIVO;
    }

    Formatos::copiarTexto(rutaCreada, carpeta, tamanoRuta);
    return OK;
}
