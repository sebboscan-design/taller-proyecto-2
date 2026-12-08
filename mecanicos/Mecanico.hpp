#ifndef MECANICO_HPP
#define MECANICO_HPP

// Mecanico.hpp
// Un mecanico del taller. eliminado == true significa "dado de baja": no
// recibe ordenes nuevas, pero sus ordenes viejas lo siguen mostrando.
//
// Responsabilidad: proteger los datos de UN mecanico (nombre no vacio,
// especialidad permitida, fecha real). "Cedula unica" y "maximo 3 ordenes
// abiertas" involucran otros registros: viven en las operaciones.
//
// Mismos atributos, orden y tipos que el struct del Proyecto 2: 176 bytes.

#include <ctime>
#include <type_traits>

class Mecanico {
    friend class GestorArchivos;

public:
    static const int TAM_NOMBRE = 100;
    static const int TAM_CEDULA = 20;
    static const int TAM_ESPECIALIDAD = 20;
    static const int TAM_FECHA = 11; // AAAA-MM-DD = 10 + '\0'

    // Constructor por defecto: cadenas vacias, numeros en cero, eliminado = false.
    Mecanico();

    // Constructor con los datos principales. La especialidad se guarda en
    // mayusculas. Lo que no sirva lo detecta estaCompleto().
    Mecanico(const char* nombre, const char* cedula, const char* especialidad, const char* fechaIngreso);

    // Getters
    int getId() const;
    const char* getNombre() const;
    const char* getCedula() const;
    const char* getEspecialidad() const;
    const char* getFechaIngreso() const;
    bool estaEliminado() const; // true = dado de baja
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;

    // Setters con validacion. La cedula (identifica a la persona) y la fecha
    // de ingreso (un hecho que ya ocurrio) no tienen setter.
    bool setNombre(const char* nombre);             // no vacio
    bool setEspecialidad(const char* especialidad); // una de las 5 (se pasa a mayusculas)

    // estaCompleto: nombre no vacio, cedula con formato, especialidad permitida
    // y fecha de ingreso AAAA-MM-DD real.
    bool estaCompleto() const;

    // tamano: bytes que ocupa en disco (176).
    static int tamano();

private:
    // Interfaz minima de GestorArchivos
    void asignarId(int nuevoId);
    void registrarCreacion(time_t momento);
    void registrarModificacion(time_t momento);
    void marcarEliminado();

    int id;
    char nombre[TAM_NOMBRE];
    char cedula[TAM_CEDULA];
    char especialidad[TAM_ESPECIALIDAD]; // MOTOR, FRENOS, ELECTRICIDAD, SUSPENSION o GENERAL
    char fechaIngreso[TAM_FECHA];        // AAAA-MM-DD
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};

// 4 + 100 + 20 + 20 + 11 + 1 = 156 (+4 de relleno) + 8 + 8 = 176
static_assert(sizeof(Mecanico) == 176, "Mecanico debe medir 176 bytes, como en el Proyecto 2");
static_assert(std::is_trivially_copyable<Mecanico>::value, "Mecanico debe poder escribirse byte a byte");

#endif
