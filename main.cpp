// main.cpp
// Solo dos cosas: preparar los archivos y entregarle el control a la Interfaz.
// No tiene menus, ni switch, ni reglas: si los tuviera, las responsabilidades
// estarian mal repartidas (seccion 5 del enunciado).

#include "taller/OperacionesTaller.hpp"
#include "interfaz/Interfaz.hpp"

int main() {
    // crea datos/ y los .bin que falten; los que existen (los del P2) no se tocan
    Resultado inicio = OperacionesTaller::prepararArchivos();

    // la Interfaz muestra el error si "inicio" fallo, y si no corre el programa
    Interfaz interfaz;
    return interfaz.ejecutar(inicio);
}
