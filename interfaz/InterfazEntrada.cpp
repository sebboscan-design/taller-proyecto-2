#include "Interfaz.hpp"
#include "../utilidades/Formatos.hpp"
#include <iostream>
#include <string>
#include <cctype>

using namespace std;

// Lee una linea completa. Si es CANCELAR devuelve false.
// Si no es un entero valido, avisa y la vuelve a pedir.
bool Interfaz::leerEntero(const char* mensaje, int& destino) {
    string linea;
    while (true) {
        cout << mensaje;
        if (!getline(cin, linea)) {
            return false; // se acabo la entrada: evita un ciclo infinito
        }
        if (linea == "CANCELAR") {
            return false;
        }

        try {
            size_t idx;
            int valor = stoi(linea, &idx);
            // no puede sobrar nada despues del numero ("12abc" no vale)
            if (idx == linea.length()) {
                destino = valor;
                return true;
            }
        } catch (...) {
            // stoi lanza si no hay numero o si no cabe en un int
        }
        cout << "Error: Por favor, ingrese un numero entero valido.\n";
    }
}

// Igual que leerEntero, pero con decimales (precios, mano de obra)
bool Interfaz::leerFlotante(const char* mensaje, float& destino) {
    string linea;
    while (true) {
        cout << mensaje;
        if (!getline(cin, linea)) {
            return false;
        }
        if (linea == "CANCELAR") {
            return false;
        }

        try {
            size_t idx;
            float valor = stof(linea, &idx);
            if (idx == linea.length()) {
                destino = valor;
                return true;
            }
        } catch (...) {
        }
        cout << "Error: Por favor, ingrese un numero decimal valido.\n";
    }
}

// Lee una linea de texto. std::string solo se usa aqui para leer (crece solo);
// despues se copia al char[] sin pasarse de su tamano.
bool Interfaz::leerTexto(const char* mensaje, char* destino, int tamanoDestino) {
    string linea;
    cout << mensaje;
    if (!getline(cin, linea)) {
        return false;
    }
    if (linea == "CANCELAR") {
        return false;
    }
    Formatos::copiarTexto(destino, linea.c_str(), tamanoDestino);
    return true;
}

// Acepta solo S o N (mayuscula o minuscula). Repite hasta que sea una de las dos
bool Interfaz::confirmar(const char* mensaje) {
    string linea;
    while (true) {
        cout << mensaje;
        if (!getline(cin, linea)) {
            return false;
        }
        if (linea.length() == 1) {
            char c = tolower((unsigned char)linea[0]);
            if (c == 's') return true;
            if (c == 'n') return false;
        }
        cout << "Error: Ingrese 'S' para si o 'N' para no.\n";
    }
}

// Pide un numero y lo repite hasta que este entre minimo y maximo
int Interfaz::leerOpcion(const char* mensaje, int minimo, int maximo) {
    int opcion;
    string mensajeRango = string(mensaje) + " (" + to_string(minimo) + "-" + to_string(maximo) + "): ";

    // reutiliza leerEntero para no repetir la validacion del numero
    while (leerEntero(mensajeRango.c_str(), opcion)) {
        if (opcion >= minimo && opcion <= maximo) {
            return opcion;
        }
        cout << "Error: La opcion debe estar entre " << minimo << " y " << maximo << ".\n";
    }
    return minimo - 1; // fuera de rango: se cancelo o se acabo la entrada
}
