#ifndef TALLER_HPP
#define TALLER_HPP

// Taller.hpp
// Datos generales del taller. taller.bin tiene un solo registro de estos, sin
// header. Se crea la primera vez que se corre el programa.
//
// Mismos atributos, mismo orden y mismos tipos que el struct del Proyecto 2:
// por eso mide 360 bytes y los static_assert de abajo lo comprueban.

#include <ctime>
#include <type_traits>

class Taller {
    friend class GestorArchivos; // solo el gestor pone las fechas

public:
    // Tamanos de los char[] (incluyen el '\0')
    static const int TAM_NOMBRE = 100;
    static const int TAM_RIF = 20;
    static const int TAM_DIRECCION = 200;
    static const int TAM_TELEFONO = 20;

    // Constructor por defecto: todo en cero (cadenas vacias, fechas 0).
    Taller();

    // Constructor con los datos principales. Guarda lo que recibe (cortando si
    // no cabe); si algo no sirve lo detecta estaCompleto().
    Taller(const char* nombre, const char* rif, const char* direccion, const char* telefono);

    // Getters (no modifican el objeto)
    const char* getNombre() const;
    const char* getRif() const;
    const char* getDireccion() const;
    const char* getTelefono() const;
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;

    // Setters: false si el valor no sirve, y el objeto conserva el anterior.
    // El RIF no tiene setter: identifica al taller y no cambia.
    bool setNombre(const char* nombre);       // no vacio
    bool setDireccion(const char* direccion); // sin regla (como en el P2): siempre true
    bool setTelefono(const char* telefono);   // sin regla (como en el P2): siempre true

    // estaCompleto: true si nombre y RIF no estan vacios (lo que pedia el P2).
    bool estaCompleto() const;

    // tamano: bytes que ocupa en disco (360).
    static int tamano();

private:
    // Lo usa GestorArchivos::crearUnico
    void registrarCreacion(time_t momento);

    char nombre[TAM_NOMBRE];
    char rif[TAM_RIF];
    char direccion[TAM_DIRECCION];
    char telefono[TAM_TELEFONO];
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};

// Si alguien cambia un atributo (o agrega uno que no se puede copiar byte a
// byte) el programa deja de compilar aqui, antes de corromper taller.bin.
static_assert(sizeof(Taller) == 360, "Taller debe medir 360 bytes, como en el Proyecto 2");
static_assert(std::is_trivially_copyable<Taller>::value, "Taller debe poder escribirse byte a byte");

#endif
