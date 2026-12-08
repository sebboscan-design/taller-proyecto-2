#ifndef GESTOR_ARCHIVOS_HPP
#define GESTOR_ARCHIVOS_HPP

// GestorArchivos.hpp
// La unica clase del sistema que abre los .bin. Lee y escribe registros y
// headers para CUALQUIER tipo de entidad: cada operacion esta escrita una sola
// vez como template, y el compilador genera la version de Vehiculo, Mecanico,
// Repuesto y OrdenServicio cuando se usa con cada uno.
//
// No aplica reglas de negocio: no sabe que es una placa, un stock ni una orden
// ABIERTA. Si un registro esta eliminado lo entrega igual; que hacer con eso lo
// deciden las operaciones de cada dominio.
//
// ---------------------------------------------------------------------------
// INTERFAZ MINIMA que el template le exige a todo tipo T que se guarde con
// guardar / leerPorId / sobrescribir / marcarEliminado / recorrer:
//
//   static int tamano();                  cuantos bytes leer/escribir y donde cae cada registro
//   int  getId() const;                   en que posicion sobrescribir
//   void asignarId(int id);               guardar le pone el proximoID del header
//   void registrarCreacion(time_t);       guardar le pone fechaCreacion y fechaUltimaModificacion
//   void registrarModificacion(time_t);   sobrescribir actualiza fechaUltimaModificacion
//   bool estaEliminado() const;           guardar no acepta eliminados; marcarEliminado no descuenta dos veces
//   void marcarEliminado();               borrado logico
//
// Taller (archivo de un solo registro, sin header) solo necesita tamano() y
// registrarCreacion(), que son los que usan crearUnico / leerUnico.
//
// asignarId, registrarCreacion, registrarModificacion y marcarEliminado son
// PRIVADOS en cada entidad: el ID y las fechas no deben tener setter publico.
// Cada entidad declara "friend class GestorArchivos;" para que solo esta
// clase pueda llamarlos. friend no agrega bytes ni rompe is_trivially_copyable.
// ---------------------------------------------------------------------------
//
// Por que los templates estan implementados aqui y no en un .cpp: el
// compilador genera el codigo de guardar<Vehiculo> recien cuando ve la
// llamada, y para eso necesita ver el cuerpo completo del template en ese
// mismo .cpp. Si el cuerpo estuviera en GestorArchivos.cpp, ese archivo no
// sabe que alguien va a usar Vehiculo y no genera nada: el enlazador termina
// con "undefined reference to GestorArchivos::guardar<Vehiculo>". (README_V3, pregunta 1)

#include "ArchivoHeader.hpp"
#include <fstream>
#include <ctime>

// Lo que devuelve una lectura por ID. Separa "ese ID no existe" de "el
// archivo fallo", porque la Interfaz muestra mensajes distintos.
enum ResultadoArchivo {
    ARCHIVO_OK,
    ARCHIVO_ID_NO_EXISTE, // el ID es menor que 1 o mayor que cantidadRegistros
    ARCHIVO_ERROR         // no se pudo abrir o leer el archivo
};

class GestorArchivos {
public:
    GestorArchivos() = delete; // solo metodos estaticos

    // ===== Operaciones que no dependen del tipo (GestorArchivos.cpp) =====

    // anotarError / ultimoArchivoConError: guarda la ruta del ultimo archivo que
    // no se pudo abrir, para que la Interfaz diga cual fallo.
    static void anotarError(const char* ruta);
    static const char* ultimoArchivoConError();

    // crearCarpeta: crea la carpeta (y las de arriba) si no existe. true si quedo.
    static bool crearCarpeta(const char* ruta);

    // existe: true si el archivo se puede abrir para leer.
    static bool existe(const char* ruta);

    // copiarArchivo: copia un archivo byte a byte (para el backup).
    static bool copiarArchivo(const char* origen, const char* destino);

    // inicializar: si el archivo no existe lo crea con el header inicial
    // (0 registros, proximoID 1, 0 activos, version 1). Si existe no lo toca.
    static bool inicializar(const char* ruta);

    // leerHeader: lee los primeros 16 bytes en destino.
    static bool leerHeader(const char* ruta, ArchivoHeader& destino);

    // actualizarHeader: escribe el header en la posicion 0 sin truncar el archivo.
    static bool actualizarHeader(const char* ruta, const ArchivoHeader& header);

    // contarActivos: registrosActivos del header, sin recorrer. -1 si falla.
    // No es template porque solo lee el header (no necesita el tamano de T).
    static int contarActivos(const char* ruta);

    // totalRegistros: cantidadRegistros del header (incluye eliminados). -1 si falla.
    static int totalRegistros(const char* ruta);

    // tamanoHeader: 16, para el mensaje de depuracion de la busqueda por ID.
    static int tamanoHeader();

    // ===== Templates: una sola implementacion para todos los tipos =====

    // posicion: byte donde empieza el registro con ese ID.
    //   = sizeof(ArchivoHeader) + (id - 1) * T::tamano()
    // Vale porque los IDs empiezan en 1, se dan en orden y nunca se borra ni se
    // mueve un registro: el indice fisico siempre es id - 1.
    template <typename T>
    static long posicion(int id);

    // guardar: agrega el registro al final. Le pone el ID (proximoID) y las dos
    // fechas, escribe el registro y DESPUES el header. El ID queda en registro.
    template <typename T>
    static bool guardar(const char* ruta, T& registro);

    // leerPorId: lee por calculo de posicion (seekg), sin recorrer. Lo entrega
    // aunque este eliminado. ARCHIVO_OK, ARCHIVO_ID_NO_EXISTE o ARCHIVO_ERROR.
    template <typename T>
    static ResultadoArchivo leerPorId(const char* ruta, int id, T& destino);

    // sobrescribir: escribe el registro en su misma posicion (segun getId()) y
    // le actualiza fechaUltimaModificacion.
    template <typename T>
    static bool sobrescribir(const char* ruta, T& registro);

    // marcarEliminado: borrado logico. Marca, sobrescribe y descuenta
    // registrosActivos. Si ya estaba eliminado no descuenta otra vez.
    template <typename T>
    static bool marcarEliminado(const char* ruta, int id);

    // recorrer: lee los registros uno a uno, en orden de ID, y por cada uno
    // llama visitar(registro). Si visitar devuelve false se deja de leer.
    // Devuelve false si el archivo no se pudo abrir o leer.
    // "visitar" puede ser cualquier cosa que se pueda llamar con un const T&
    // y devuelva bool; en las operaciones son lambdas.
    template <typename T, typename Visitante>
    static bool recorrer(const char* ruta, Visitante visitar);

    // registrosReales: cuantos registros completos hay segun el tamano del
    // archivo en bytes, sin creerle al header (verificacion de integridad). -1 si falla.
    template <typename T>
    static int registrosReales(const char* ruta);

    // leerCrudo: lee el registro de indice fisico "indice" (0, 1, 2...) sin
    // mirar el header (verificacion de integridad).
    template <typename T>
    static bool leerCrudo(const char* ruta, int indice, T& destino);

    // crearUnico / leerUnico: archivos de un solo registro sin header (taller.bin).
    // crearUnico le pone las dos fechas y crea el archivo de cero.
    template <typename T>
    static bool crearUnico(const char* ruta, T& registro);
    template <typename T>
    static bool leerUnico(const char* ruta, T& destino);
};

// ======================= Implementacion de los templates =======================

template <typename T>
long GestorArchivos::posicion(int id) {
    return (long)sizeof(ArchivoHeader) + (long)(id - 1) * T::tamano();
}

template <typename T>
bool GestorArchivos::guardar(const char* ruta, T& registro) {
    // un registro eliminado no puede entrar como nuevo: el header contaria un
    // activo que no lo es
    if (registro.estaEliminado()) return false;

    ArchivoHeader header;
    if (!leerHeader(ruta, header)) return false;

    registro.asignarId(header.proximoID);
    registro.registrarCreacion(time(nullptr));

    std::fstream archivo(ruta, std::ios::in | std::ios::out | std::ios::binary);
    if (!archivo.is_open()) {
        anotarError(ruta);
        return false;
    }

    // primero el registro y despues el header: si algo se corta en medio, el
    // header queda atrasado y la verificacion de integridad lo detecta
    archivo.seekp(posicion<T>(registro.getId()));
    archivo.write(reinterpret_cast<const char*>(&registro), T::tamano());

    header.cantidadRegistros++;
    header.registrosActivos++;
    header.proximoID++;
    archivo.seekp(0);
    archivo.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));

    bool bien = archivo.good();
    archivo.close();
    return bien;
}

template <typename T>
ResultadoArchivo GestorArchivos::leerPorId(const char* ruta, int id, T& destino) {
    ArchivoHeader header;
    if (!leerHeader(ruta, header)) return ARCHIVO_ERROR;
    if (id < 1 || id > header.cantidadRegistros) return ARCHIVO_ID_NO_EXISTE;

    std::ifstream archivo(ruta, std::ios::binary);
    if (!archivo.is_open()) {
        anotarError(ruta);
        return ARCHIVO_ERROR;
    }

    archivo.seekg(posicion<T>(id));
    archivo.read(reinterpret_cast<char*>(&destino), T::tamano());
    bool bien = archivo.gcount() == T::tamano();
    archivo.close();
    return bien ? ARCHIVO_OK : ARCHIVO_ERROR;
}

template <typename T>
bool GestorArchivos::sobrescribir(const char* ruta, T& registro) {
    ArchivoHeader header;
    if (!leerHeader(ruta, header)) return false;
    if (registro.getId() < 1 || registro.getId() > header.cantidadRegistros) return false;

    std::fstream archivo(ruta, std::ios::in | std::ios::out | std::ios::binary);
    if (!archivo.is_open()) {
        anotarError(ruta);
        return false;
    }

    registro.registrarModificacion(time(nullptr));
    archivo.seekp(posicion<T>(registro.getId()));
    archivo.write(reinterpret_cast<const char*>(&registro), T::tamano());
    bool bien = archivo.good();
    archivo.close();
    return bien;
}

template <typename T>
bool GestorArchivos::marcarEliminado(const char* ruta, int id) {
    T registro;
    if (leerPorId<T>(ruta, id, registro) != ARCHIVO_OK) return false;
    if (registro.estaEliminado()) return true; // ya estaba, no se descuenta dos veces

    registro.marcarEliminado();
    if (!sobrescribir<T>(ruta, registro)) return false;

    ArchivoHeader header;
    if (!leerHeader(ruta, header)) return false;
    header.registrosActivos--;
    return actualizarHeader(ruta, header);
}

template <typename T, typename Visitante>
bool GestorArchivos::recorrer(const char* ruta, Visitante visitar) {
    ArchivoHeader header;
    if (!leerHeader(ruta, header)) return false;

    std::ifstream archivo(ruta, std::ios::binary);
    if (!archivo.is_open()) {
        anotarError(ruta);
        return false;
    }

    // el archivo se abre una sola vez y se lee de corrido: los registros
    // estan pegados uno detras de otro desde el byte 16
    archivo.seekg(posicion<T>(1));
    for (int i = 0; i < header.cantidadRegistros; i++) {
        T registro; // solo hay un registro en memoria a la vez
        archivo.read(reinterpret_cast<char*>(&registro), T::tamano());
        if (archivo.gcount() != T::tamano()) {
            archivo.close();
            return false;
        }
        if (!visitar(registro)) break;
    }
    archivo.close();
    return true;
}

template <typename T>
int GestorArchivos::registrosReales(const char* ruta) {
    std::ifstream archivo(ruta, std::ios::binary);
    if (!archivo.is_open()) {
        anotarError(ruta);
        return -1;
    }

    archivo.seekg(0, std::ios::end);
    long bytes = (long)archivo.tellg();
    archivo.close();

    long bytesRegistros = bytes - (long)sizeof(ArchivoHeader);
    if (bytesRegistros < 0) return 0;
    return (int)(bytesRegistros / T::tamano());
}

template <typename T>
bool GestorArchivos::leerCrudo(const char* ruta, int indice, T& destino) {
    std::ifstream archivo(ruta, std::ios::binary);
    if (!archivo.is_open()) {
        anotarError(ruta);
        return false;
    }

    archivo.seekg((long)sizeof(ArchivoHeader) + (long)indice * T::tamano());
    archivo.read(reinterpret_cast<char*>(&destino), T::tamano());
    bool bien = archivo.gcount() == T::tamano();
    archivo.close();
    return bien;
}

template <typename T>
bool GestorArchivos::crearUnico(const char* ruta, T& registro) {
    std::ofstream archivo(ruta, std::ios::binary);
    if (!archivo.is_open()) {
        anotarError(ruta);
        return false;
    }

    registro.registrarCreacion(time(nullptr));
    archivo.write(reinterpret_cast<const char*>(&registro), T::tamano());
    bool bien = archivo.good();
    archivo.close();
    return bien;
}

template <typename T>
bool GestorArchivos::leerUnico(const char* ruta, T& destino) {
    std::ifstream archivo(ruta, std::ios::binary);
    if (!archivo.is_open()) {
        anotarError(ruta);
        return false;
    }

    archivo.read(reinterpret_cast<char*>(&destino), T::tamano());
    bool bien = archivo.gcount() == T::tamano();
    archivo.close();
    return bien;
}

#endif
