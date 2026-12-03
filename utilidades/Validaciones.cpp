#include "Validaciones.hpp"
#include <cstring>
#include <cctype>

bool Validaciones::esTextoVacio(const char* texto) {
    // "   " tampoco sirve como nombre
    for (int i = 0; texto[i] != '\0'; i++) {
        if (!isspace((unsigned char)texto[i])) return false;
    }
    return true;
}

bool Validaciones::estaEnRango(int valor, int minimo, int maximo) {
    return valor >= minimo && valor <= maximo;
}

bool Validaciones::esFechaValida(const char* fecha) {
    // formato exacto AAAA-MM-DD: 10 caracteres, guiones en las posiciones 4 y 7
    if (strlen(fecha) != 10) return false;
    if (fecha[4] != '-' || fecha[7] != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (!isdigit((unsigned char)fecha[i])) return false;
    }

    int anio = (fecha[0]-'0')*1000 + (fecha[1]-'0')*100 + (fecha[2]-'0')*10 + (fecha[3]-'0');
    int mes = (fecha[5]-'0')*10 + (fecha[6]-'0');
    int dia = (fecha[8]-'0')*10 + (fecha[9]-'0');

    if (anio < 1900 || mes < 1 || mes > 12 || dia < 1) return false;

    int diasPorMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool esBisiesto = (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
    if (esBisiesto) diasPorMes[1] = 29; // el 29 de febrero solo en bisiestos

    return dia <= diasPorMes[mes - 1];
}

bool Validaciones::esPlacaValida(const char* placa) {
    // placas venezolanas: 6 o 7 caracteres, solo letras y numeros
    int largo = strlen(placa);
    if (largo < 6 || largo > 7) return false;
    for (int i = 0; i < largo; i++) {
        if (!isalnum((unsigned char)placa[i])) return false;
    }
    return true;
}

bool Validaciones::esCedulaValida(const char* cedula) {
    // se acepta "12345678" o con prefijo "V-12345678", "E-...", "J-..."
    int inicio = 0;
    char primera = toupper((unsigned char)cedula[0]);
    if ((primera == 'V' || primera == 'E' || primera == 'J') && cedula[1] == '-') {
        inicio = 2;
    }

    if (cedula[inicio] == '\0') return false; // "" o "V-" solo no valen
    for (int i = inicio; cedula[i] != '\0'; i++) {
        if (!isdigit((unsigned char)cedula[i])) return false;
    }
    return true;
}

bool Validaciones::esEspecialidadValida(const char* especialidad) {
    // las cinco que maneja el taller segun el enunciado
    const char* permitidas[] = {"MOTOR", "FRENOS", "ELECTRICIDAD", "SUSPENSION", "GENERAL"};
    for (int i = 0; i < 5; i++) {
        if (strcmp(especialidad, permitidas[i]) == 0) return true;
    }
    return false;
}
