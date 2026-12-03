#include "Formatos.hpp"
#include <cstring>
#include <cctype>

void Formatos::copiarTexto(char* destino, const char* origen, int tamanoDestino) {
    // strncpy a secas no cierra el texto con '\0' si no cabe, por eso el ultimo paso
    strncpy(destino, origen, tamanoDestino - 1);
    destino[tamanoDestino - 1] = '\0';
}

void Formatos::convertirAMayusculas(char* texto) {
    for (int i = 0; texto[i] != '\0'; i++) {
        texto[i] = toupper((unsigned char)texto[i]);
    }
}

bool Formatos::contieneSinMayusculas(const char* texto, const char* subcadena) {
    // para buscar "gonz" y encontrar a "Maria Gonzalez"
    int largoTexto = strlen(texto);
    int largoSub = strlen(subcadena);
    if (largoSub == 0) return true;

    for (int inicio = 0; inicio + largoSub <= largoTexto; inicio++) {
        bool coincide = true;
        for (int j = 0; j < largoSub; j++) {
            if (tolower((unsigned char)texto[inicio + j]) !=
                tolower((unsigned char)subcadena[j])) {
                coincide = false;
                break;
            }
        }
        if (coincide) return true;
    }
    return false;
}

void Formatos::fechaActual(char* destino) {
    // strftime en vez de sprintf: escribe a lo sumo 11 bytes (10 + '\0') y el
    // compilador no tiene que suponer que el anio podria tener 11 cifras
    time_t ahora = time(nullptr);
    strftime(destino, 11, "%Y-%m-%d", localtime(&ahora));
}

void Formatos::marcaDeTiempo(char* destino, int tamano) {
    time_t ahora = time(nullptr);
    strftime(destino, tamano, "%Y-%m-%d_%H-%M", localtime(&ahora));
}

void Formatos::fechaHoraLegible(time_t momento, char* destino, int tamano) {
    if (momento == 0) {
        copiarTexto(destino, "(sin fecha)", tamano);
        return;
    }
    strftime(destino, tamano, "%Y-%m-%d %H:%M", localtime(&momento));
}

std::string Formatos::recortar(const char* texto, int maximo) {
    return std::string(texto).substr(0, maximo);
}

std::string Formatos::lineaSeparadora(int largo, char caracter) {
    return std::string(largo, caracter);
}
