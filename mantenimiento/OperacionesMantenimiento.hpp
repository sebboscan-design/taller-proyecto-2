#ifndef OPERACIONES_MANTENIMIENTO_HPP
#define OPERACIONES_MANTENIMIENTO_HPP

// OperacionesMantenimiento.hpp
// Verificacion de integridad y backup. No son de un solo dominio (revisan los
// cinco archivos a la vez), por eso tienen su propia carpeta.

#include "../utilidades/Resultado.hpp"

const int MAX_PROBLEMAS = 50;   // problemas que se guardan con su mensaje
// Largo maximo de cada mensaje, con el '\0'. Casi todos miden menos de 90; el
// peor caso es "ROTO: Orden #N esta ABIERTA y su mecanico <nombre> esta dado de
// baja" con un nombre de 99 letras: 160 caracteres, y snprintf corta la ultima
// letra en vez de desbordar.
const int LARGO_PROBLEMA = 160;

// ReporteIntegridad: lo que encontro verificarIntegridad. Las operaciones
// arman los mensajes ("ROTO: ...") y la Interfaz solo los imprime.
class ReporteIntegridad {
public:
    ReporteIntegridad(); // todo en cero, sin problemas

    // anotarProblema: guarda el mensaje si todavia hay lugar (los primeros
    // MAX_PROBLEMAS) y siempre suma 1 al total.
    void anotarProblema(const char* mensaje);

    void setVerificados(int vehiculos, int mecanicos, int repuestos, int ordenes);

    int getVehiculosVerificados() const;
    int getMecanicosVerificados() const;
    int getRepuestosVerificados() const;
    int getOrdenesVerificadas() const;
    int getProblemas() const;         // total encontrado (puede pasar de MAX_PROBLEMAS)
    int getMensajesGuardados() const; // cuantos mensajes hay (maximo MAX_PROBLEMAS)
    const char* getMensaje(int posicion) const;

private:
    int vehiculosVerificados;
    int mecanicosVerificados;
    int repuestosVerificados;
    int ordenesVerificadas;
    int problemas;
    char mensajes[MAX_PROBLEMAS][LARGO_PROBLEMA];
};

class OperacionesMantenimiento {
public:
    OperacionesMantenimiento() = delete;

    // verificarIntegridad: recorre los .bin un registro a la vez y SIN creerle
    // al header (justamente uno de los chequeos es el header). Reporta:
    //  - ordenes que apuntan a un vehiculo o mecanico que no existe
    //  - ordenes ABIERTAS con vehiculo eliminado o mecanico de baja
    //  - lineas que apuntan a un repuesto que no existe
    //  - repuestos con stock negativo
    //  - headers cuyo conteo no coincide con lo que tiene el archivo
    // OK (aunque haya problemas: estan en el reporte) o ERROR_ARCHIVO.
    static Resultado verificarIntegridad(ReporteIntegridad& reporte);

    // crearBackup: crea backup_AAAA-MM-DD_HH-MM y copia byte a byte los cinco
    // .bin de datos/. Deja el nombre de la carpeta en rutaCreada.
    // OK o ERROR_ARCHIVO.
    static Resultado crearBackup(char* rutaCreada, int tamanoRuta);
};

#endif
