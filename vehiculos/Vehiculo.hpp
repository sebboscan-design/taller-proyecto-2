#ifndef VEHICULO_HPP
#define VEHICULO_HPP

// Vehiculo.hpp
// Un carro con los datos de su dueno.
//
// Responsabilidad: guardar y proteger los datos de UN vehiculo y validar las
// reglas que dependen solo de el (anio entre 1950 y 2027, el kilometraje solo
// sube, marca no vacia...). No abre archivos, no usa cin/cout y no consulta
// otros vehiculos: por eso "placa unica" NO esta aqui (esta en OperacionesVehiculos).
//
// Mismos atributos, mismo orden y mismos tipos que el struct del Proyecto 2:
// 288 bytes, comprobado con static_assert al final.

#include <ctime>
#include <type_traits>

class Vehiculo {
    friend class GestorArchivos; // el unico que puede poner ID, fechas y eliminado

public:
    // Rango del anio (segundo nivel de validacion: tiene sentido para un vehiculo?)
    static const int ANIO_MINIMO = 1950;
    static const int ANIO_MAXIMO = 2027;

    // Tamanos de los char[] (incluyen el '\0')
    static const int TAM_PLACA = 10;
    static const int TAM_MARCA = 50;
    static const int TAM_MODELO = 50;
    static const int TAM_NOMBRE = 100;
    static const int TAM_CEDULA = 20;
    static const int TAM_TELEFONO = 20;

    // Constructor por defecto: cadenas vacias, numeros en cero, eliminado = false.
    Vehiculo();

    // Constructor con los datos principales. La placa se guarda en mayusculas.
    // Guarda lo que recibe: como un constructor no puede devolver "rechazado",
    // quien lo use tiene que preguntar estaCompleto() antes de guardarlo.
    Vehiculo(const char* placa, const char* marca, const char* modelo, int anio, int kilometraje,
             const char* nombrePropietario, const char* cedulaPropietario,
             const char* telefonoPropietario);

    // Getters (const: no modifican el objeto)
    int getId() const;
    const char* getPlaca() const;
    const char* getMarca() const;
    const char* getModelo() const;
    int getAnio() const;
    int getKilometraje() const;
    const char* getNombrePropietario() const;
    const char* getCedulaPropietario() const;
    const char* getTelefonoPropietario() const;
    bool estaEliminado() const;
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;

    // Setters con validacion: devuelven false si el valor no sirve y el objeto
    // se queda con el valor que tenia. La placa, el ID y las fechas no tienen
    // setter publico porque no deben cambiar despues de crearse.
    bool setMarca(const char* marca);                 // no vacia
    bool setModelo(const char* modelo);               // no vacio
    bool setAnio(int anio);                           // 1950 a 2027
    bool setKilometraje(int kilometraje);             // >= al actual (solo sube)
    bool setNombrePropietario(const char* nombre);    // no vacio
    bool setCedulaPropietario(const char* cedula);    // formato de cedula
    bool setTelefonoPropietario(const char* telefono); // sin regla (como en el P2): siempre true

    // estaCompleto: true si todos los datos obligatorios estan y son validos:
    // placa con formato, marca/modelo/propietario no vacios, anio en rango,
    // kilometraje >= 0 y cedula con formato.
    bool estaCompleto() const;

    // tamano: bytes que ocupa en disco (288).
    static int tamano();

private:
    // Las reglas, cada una una sola vez. Las usan los setters y estaCompleto()
    static bool esAnioValido(int anio);
    static bool esTextoObligatorioValido(const char* texto);

    // Interfaz minima de GestorArchivos (privada: solo el gestor, por friend)
    void asignarId(int nuevoId);
    void registrarCreacion(time_t momento);
    void registrarModificacion(time_t momento);
    void marcarEliminado();

    int id;                                // tambien dice su posicion en el archivo (id - 1)
    char placa[TAM_PLACA];                 // en mayusculas
    char marca[TAM_MARCA];
    char modelo[TAM_MODELO];
    int anio;                              // 1950 a 2027
    int kilometraje;                       // ultimo km registrado; solo puede subir
    char nombrePropietario[TAM_NOMBRE];
    char cedulaPropietario[TAM_CEDULA];
    char telefonoPropietario[TAM_TELEFONO];
    bool eliminado;                        // borrado logico
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};

// 4 + 10 + 50 + 50 = 114 (+2 de relleno) + 4 + 4 + 100 + 20 + 20 = 264
// + 1 (bool) = 265 (+7 de relleno para alinear el time_t a 8) + 8 + 8 = 288
static_assert(sizeof(Vehiculo) == 288, "Vehiculo debe medir 288 bytes, como en el Proyecto 2");
static_assert(std::is_trivially_copyable<Vehiculo>::value, "Vehiculo debe poder escribirse byte a byte");

#endif
