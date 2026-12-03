#ifndef FORMATOS_HPP
#define FORMATOS_HPP

// Formatos.hpp
// Presentacion y normalizacion de texto y fechas: copiar texto a un char[] sin
// desbordarlo, pasar a mayusculas, comparar sin mayusculas, fechas legibles y
// ayudas para alinear tablas. No conoce entidades ni archivos y no usa cout:
// devuelve el texto y quien lo necesita decide que hacer con el.
//
// Solo metodos estaticos; el constructor esta borrado y no se puede instanciar.

#include <ctime>   // time_t (parametro de fechaHoraLegible)
#include <string>  // std::string (lo devuelven recortar y lineaSeparadora)

class Formatos {
public:
    Formatos() = delete;

    // copiarTexto: copia origen en destino sin pasarse de tamanoDestino.
    // Siempre deja el '\0' al final, aunque el texto no quepa completo.
    static void copiarTexto(char* destino, const char* origen, int tamanoDestino);

    // convertirAMayusculas: cambia el texto a mayusculas en el mismo arreglo.
    // Asi "ab123cd" y "AB123CD" cuentan como la misma placa.
    static void convertirAMayusculas(char* texto);

    // contieneSinMayusculas: true si subcadena aparece dentro de texto sin
    // importar mayusculas. Con subcadena vacia devuelve true (sirve como "todos").
    static bool contieneSinMayusculas(const char* texto, const char* subcadena);

    // fechaActual: escribe la fecha de hoy como AAAA-MM-DD (destino >= 11 chars).
    static void fechaActual(char* destino);

    // marcaDeTiempo: escribe la fecha y hora actual como AAAA-MM-DD_HH-MM
    // (sirve para nombres de carpeta, no lleva ':' que Windows no acepta).
    static void marcaDeTiempo(char* destino, int tamano);

    // fechaHoraLegible: convierte un time_t (fechaCreacion, fechaUltimaModificacion)
    // en "AAAA-MM-DD HH:MM". Si el time_t es 0 escribe "(sin fecha)".
    static void fechaHoraLegible(time_t momento, char* destino, int tamano);

    // recortar: los primeros "maximo" caracteres del texto, para que no rompa
    // el ancho de una columna.
    static std::string recortar(const char* texto, int maximo);

    // lineaSeparadora: "largo" veces el caracter (por ejemplo 78 guiones).
    static std::string lineaSeparadora(int largo, char caracter);
};

#endif
