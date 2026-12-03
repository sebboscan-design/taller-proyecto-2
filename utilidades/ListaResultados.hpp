#ifndef LISTA_RESULTADOS_HPP
#define LISTA_RESULTADOS_HPP

// ListaResultados.hpp
// Lo que llenan las busquedas que encuentran varios registros.
//
// En el Proyecto 2 habia cuatro structs casi iguales (ListaVehiculos,
// ListaMecanicos, ListaRepuestos, ListaOrdenes): solo cambiaba el tipo. Es la
// misma duplicacion que el enunciado pide quitar en la persistencia, asi que
// aqui se quita igual: un solo template para cualquier tipo.
//
// Guarda COPIAS (los datos viven en disco, no hay un arreglo al que apuntar),
// como maximo MAX_RESULTADOS. Si llega uno mas, no entra y queda hayMas() = true
// para que la Interfaz avise. Es un arreglo fijo: no hay new ni delete[].
//
// Es template, asi que todo esta implementado aqui en el .hpp.

// Maximo de resultados por busqueda (el mismo valor del Proyecto 2)
const int MAX_RESULTADOS = 20;

template <typename T>
class ListaResultados {
public:
    // Lista vacia
    ListaResultados() : cantidad(0), hayMasResultados(false) {}

    // limpiar: la deja vacia otra vez.
    void limpiar() {
        cantidad = 0;
        hayMasResultados = false;
    }

    // agregar: guarda una copia al final. Si ya hay MAX_RESULTADOS no la guarda,
    // marca hayMas y devuelve false (quien recorre deja de buscar).
    bool agregar(const T& elemento) {
        if (cantidad == MAX_RESULTADOS) {
            hayMasResultados = true;
            return false;
        }
        items[cantidad] = elemento;
        cantidad++;
        return true;
    }

    // obtener: el elemento en la posicion i (0 <= i < getCantidad()), solo lectura.
    const T& obtener(int i) const { return items[i]; }

    int getCantidad() const { return cantidad; }
    bool hayMas() const { return hayMasResultados; }

private:
    T items[MAX_RESULTADOS];
    int cantidad;           // cuantas posiciones de items valen
    bool hayMasResultados;  // true si quedo algun resultado sin entrar
};

#endif
