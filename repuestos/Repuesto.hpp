#ifndef REPUESTO_HPP
#define REPUESTO_HPP

// Repuesto.hpp
// Un articulo del inventario.
//
// Responsabilidad: proteger los datos de UN repuesto: precio > 0, stock que
// nunca queda negativo, stock minimo >= 0, y decir si esta en BAJO STOCK.
// "Codigo unico" y "no se elimina si sale en una orden" involucran otros
// registros: viven en OperacionesRepuestos.
//
// Mismos atributos, orden y tipos que el struct del Proyecto 2: 208 bytes.

#include "../utilidades/Resultado.hpp" // descontarStock devuelve Resultado
#include <ctime>
#include <type_traits>

class Repuesto {
    friend class GestorArchivos;

public:
    static const int TAM_CODIGO = 20;
    static const int TAM_NOMBRE = 100;
    static const int TAM_MARCA = 50;

    // Constructor por defecto: cadenas vacias, numeros en cero, eliminado = false.
    Repuesto();

    // Constructor con los datos principales. El codigo se guarda en mayusculas.
    // Lo que no sirva (precio 0, stock negativo...) lo detecta estaCompleto().
    Repuesto(const char* codigo, const char* nombre, const char* marca,
             float precio, int stock, int stockMinimo);

    // Getters
    int getId() const;
    const char* getCodigo() const;
    const char* getNombre() const;
    const char* getMarca() const;
    float getPrecio() const;
    int getStock() const;
    int getStockMinimo() const;
    bool estaEliminado() const;
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;

    // Setters con validacion (false = rechazado, el objeto no cambia).
    // El codigo no tiene setter: identifica al repuesto.
    // El stock no tiene setter directo: solo se mueve con aumentar/descontar,
    // asi nadie puede "inventar" un stock sin una entrada o una venta.
    bool setNombre(const char* nombre);  // no vacio
    bool setMarca(const char* marca);    // no vacia
    bool setPrecio(float precio);        // > 0 (precio 0 -> rechazado, Caso de Uso 3)
    bool setStockMinimo(int stockMinimo); // >= 0

    // aumentarStock: suma unidades (entrada de mercancia o devolucion de una
    // orden). false si cantidad <= 0.
    bool aumentarStock(int cantidad);

    // descontarStock: resta unidades para una orden.
    // OK; ERROR_DATO_INVALIDO si cantidad <= 0; ERROR_STOCK_INSUFICIENTE si no alcanza.
    // Si falla, el stock no cambia.
    Resultado descontarStock(int cantidad);

    // tieneBajoStock: true si stock <= stockMinimo.
    bool tieneBajoStock() const;

    // estaCompleto: codigo, nombre y marca no vacios, precio > 0, stock >= 0
    // y stock minimo >= 0.
    bool estaCompleto() const;

    // tamano: bytes que ocupa en disco (208).
    static int tamano();

private:
    // Interfaz minima de GestorArchivos
    void asignarId(int nuevoId);
    void registrarCreacion(time_t momento);
    void registrarModificacion(time_t momento);
    void marcarEliminado();

    int id;
    char codigo[TAM_CODIGO]; // en mayusculas
    char nombre[TAM_NOMBRE];
    char marca[TAM_MARCA];
    float precio;            // precio actual; las ordenes guardan su propia copia
    int stock;
    int stockMinimo;         // si stock <= stockMinimo se marca BAJO STOCK
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};

// 4 + 20 + 100 + 50 = 174 (+2) + 4 + 4 + 4 = 188 + 1 = 189 (+3) = 192 + 8 + 8 = 208
static_assert(sizeof(Repuesto) == 208, "Repuesto debe medir 208 bytes, como en el Proyecto 2");
static_assert(std::is_trivially_copyable<Repuesto>::value, "Repuesto debe poder escribirse byte a byte");

#endif
