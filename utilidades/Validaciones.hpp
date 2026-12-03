#ifndef VALIDACIONES_HPP
#define VALIDACIONES_HPP

// Validaciones.hpp
// Primer nivel de validacion: "el dato tiene la FORMA correcta?".
// No conoce entidades ni archivos: recibe un texto o un numero y dice si
// tiene el formato esperado. Que rango usar o que campo es obligatorio lo
// decide cada entidad (segundo nivel) y si el dato choca con otros registros
// lo deciden las operaciones (tercer nivel).
//
// Solo tiene metodos estaticos y no se puede instanciar: el constructor esta
// borrado (= delete), asi que "Validaciones v;" no compila (Caso de Uso 6).

class Validaciones {
public:
    Validaciones() = delete;

    // esTextoVacio: true si el texto no tiene nada o solo tiene espacios.
    static bool esTextoVacio(const char* texto);

    // estaEnRango: true si minimo <= valor <= maximo (los dos extremos valen).
    static bool estaEnRango(int valor, int minimo, int maximo);

    // esFechaValida: true si la fecha es AAAA-MM-DD, el anio >= 1900 y el dia
    // existe en ese mes (revisa bisiestos).
    static bool esFechaValida(const char* fecha);

    // esPlacaValida: true si tiene 6 o 7 caracteres, solo letras y numeros.
    static bool esPlacaValida(const char* placa);

    // esCedulaValida: true si son solo numeros, o numeros con prefijo V-, E- o J-.
    static bool esCedulaValida(const char* cedula);

    // esEspecialidadValida: true si es MOTOR, FRENOS, ELECTRICIDAD, SUSPENSION o GENERAL
    // (exacto, en mayusculas: quien llama la convierte antes).
    static bool esEspecialidadValida(const char* especialidad);
};

#endif
