#include "GestorArchivos.hpp"
#include <filesystem>
#include <system_error>

using namespace std;

// Ruta del ultimo archivo que no se pudo abrir. Es "static" de archivo: solo
// GestorArchivos.cpp la ve; los demas la consultan con ultimoArchivoConError().
static char archivoConError[100] = "";

void GestorArchivos::anotarError(const char* ruta) {
    int i = 0;
    for (; ruta[i] != '\0' && i < 99; i++) archivoConError[i] = ruta[i];
    archivoConError[i] = '\0';
}

const char* GestorArchivos::ultimoArchivoConError() {
    return archivoConError;
}

bool GestorArchivos::crearCarpeta(const char* ruta) {
    // filesystem solo se usa para crear carpetas; todo lo demas es fstream.
    // Con error_code no lanza excepcion si falla: se revisa despues con is_directory
    error_code error;
    filesystem::create_directories(ruta, error);
    return filesystem::is_directory(ruta);
}

bool GestorArchivos::existe(const char* ruta) {
    ifstream archivo(ruta, ios::binary);
    bool abierto = archivo.is_open();
    archivo.close();
    return abierto;
}

bool GestorArchivos::copiarArchivo(const char* origen, const char* destino) {
    ifstream entrada(origen, ios::binary);
    if (!entrada.is_open()) {
        anotarError(origen);
        return false;
    }
    ofstream salida(destino, ios::binary);
    if (!salida.is_open()) {
        anotarError(destino);
        return false;
    }

    char byte;
    while (entrada.get(byte)) {
        salida.put(byte);
    }
    bool bien = salida.good();
    entrada.close();
    salida.close();
    return bien;
}

bool GestorArchivos::inicializar(const char* ruta) {
    // si ya existe no se toca, para no borrar lo que habia (los .bin del P2)
    if (existe(ruta)) return true;

    ofstream nuevo(ruta, ios::binary);
    if (!nuevo.is_open()) {
        anotarError(ruta);
        return false;
    }

    ArchivoHeader header;
    header.cantidadRegistros = 0;
    header.proximoID = 1;
    header.registrosActivos = 0;
    header.version = 1;
    nuevo.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
    bool bien = nuevo.good();
    nuevo.close();
    return bien;
}

bool GestorArchivos::leerHeader(const char* ruta, ArchivoHeader& destino) {
    ifstream archivo(ruta, ios::binary);
    if (!archivo.is_open()) {
        anotarError(ruta);
        return false;
    }

    archivo.seekg(0);
    archivo.read(reinterpret_cast<char*>(&destino), sizeof(ArchivoHeader));
    bool bien = archivo.gcount() == sizeof(ArchivoHeader);
    archivo.close();
    return bien;
}

bool GestorArchivos::actualizarHeader(const char* ruta, const ArchivoHeader& header) {
    // in|out para no truncar el archivo: solo se pisan los 16 bytes del header
    fstream archivo(ruta, ios::in | ios::out | ios::binary);
    if (!archivo.is_open()) {
        anotarError(ruta);
        return false;
    }

    archivo.seekp(0);
    archivo.write(reinterpret_cast<const char*>(&header), sizeof(ArchivoHeader));
    bool bien = archivo.good();
    archivo.close();
    return bien;
}

int GestorArchivos::contarActivos(const char* ruta) {
    ArchivoHeader header;
    if (!leerHeader(ruta, header)) return -1;
    return header.registrosActivos;
}

int GestorArchivos::totalRegistros(const char* ruta) {
    ArchivoHeader header;
    if (!leerHeader(ruta, header)) return -1;
    return header.cantidadRegistros;
}

int GestorArchivos::tamanoHeader() {
    return (int)sizeof(ArchivoHeader);
}
