#ifndef ORDEN_SERVICIO_HPP
#define ORDEN_SERVICIO_HPP

// OrdenServicio.hpp
// Una orden de servicio con su detalle adentro.
//
// Diseno del detalle (el mismo del Proyecto 2): la orden trae un arreglo fijo
// de 15 lineas y un contador numLineas. Todas las ordenes miden 464 bytes, se
// ubican por calculo y con un solo read se tiene la orden completa.
//
// Como las lineas son parte del registro, ESTA clase es el unico lugar del
// sistema con las reglas de las lineas (seccion 3.3 del enunciado):
//   - acumular unidades si el repuesto ya esta (con su precio historico)
//   - quitar una linea corriendo las de despues
//   - no pasar de 15 lineas distintas
//   - calcular subtotal y total con los precios guardados en cada linea
//   - solo se tocan las lineas mientras la orden esta ABIERTA
// Lo que necesita otros registros (que el repuesto exista, que haya stock,
// que el mecanico tenga cupo) esta en OperacionesOrdenes.

#include "DetalleOrden.hpp"                // el arreglo de lineas necesita el tipo completo
#include "../utilidades/Resultado.hpp"     // agregarLinea, quitarLinea y cerrar devuelven Resultado
#include <ctime>
#include <type_traits>

class OrdenServicio {
    friend class GestorArchivos;

public:
    // Maximo de repuestos distintos por orden. Es 15 porque el enunciado del
    // Proyecto 2 pedia "al menos 15" y cada linea cuesta 12 bytes en TODAS las
    // ordenes (se use o no). Ya no puede cambiar: 16 lineas = 476 bytes y
    // ordenes.bin del Proyecto 2 dejaria de leerse (el static_assert lo impide).
    static const int MAX_LINEAS = 15;

    static const int TAM_FECHA = 11;        // AAAA-MM-DD + '\0'
    static const int TAM_ESTADO = 12;       // "ABIERTA" / "CERRADA" / "ANULADA" (7 + '\0', sobra)
    static const int TAM_DESCRIPCION = 200;

    // Los tres estados posibles, tal como se guardan en disco
    static constexpr const char* ESTADO_ABIERTA = "ABIERTA";
    static constexpr const char* ESTADO_CERRADA = "CERRADA";
    static constexpr const char* ESTADO_ANULADA = "ANULADA";

    // Constructor por defecto: todo en cero, sin lineas, eliminado = false.
    OrdenServicio();

    // Constructor con los datos principales: una orden ABIERTA, sin lineas y
    // con mano de obra 0. Lo que no sirva lo detecta estaCompleto().
    OrdenServicio(int idVehiculo, int idMecanico, const char* fechaApertura,
                  const char* descripcionFalla, int kilometrajeIngreso);

    // Getters
    int getId() const;
    int getIdVehiculo() const;
    int getIdMecanico() const;
    const char* getFechaApertura() const;
    const char* getFechaCierre() const; // vacia mientras este ABIERTA
    const char* getEstado() const;
    const char* getDescripcionFalla() const;
    int getKilometrajeIngreso() const;
    float getManoObra() const;
    int getNumLineas() const;
    DetalleOrden getLinea(int posicion) const; // copia; linea vacia si la posicion no vale
    bool estaEliminado() const; // las ordenes no se eliminan, se anulan: siempre false
    time_t getFechaCreacion() const;
    time_t getFechaUltimaModificacion() const;

    bool estaAbierta() const;
    bool estaCerrada() const;
    bool estaAnulada() const;

    // --- Reglas de las lineas (solo aqui) ---

    // buscarLinea: posicion de la linea de ese repuesto, o -1 si no esta.
    int buscarLinea(int idRepuesto) const;

    // contieneRepuesto: true si ese repuesto esta en alguna linea.
    bool contieneRepuesto(int idRepuesto) const;

    // unidadesDeRepuesto: unidades de ese repuesto en la orden (0 si no esta).
    int unidadesDeRepuesto(int idRepuesto) const;

    // agregarLinea: si el repuesto ya esta suma las unidades y conserva el
    // precio que tenia; si no, crea una linea con precioActual.
    // OK; ERROR_ESTADO_INVALIDO (no ABIERTA); ERROR_DATO_INVALIDO (cantidad <= 0);
    // ERROR_LIMITE_LINEAS (ya hay 15 distintos). Si falla, la orden no cambia.
    Resultado agregarLinea(int idRepuesto, int cantidad, float precioActual);

    // quitarLinea: quita la linea completa de ese repuesto, corre las de
    // despues para tapar el hueco y deja en unidadesQuitadas cuantas tenia.
    // OK; ERROR_ESTADO_INVALIDO; ERROR_REPUESTO_NO_ESTA.
    Resultado quitarLinea(int idRepuesto, int& unidadesQuitadas);

    // calcularSubtotalRepuestos: suma de cantidad * precioUnitario de cada linea.
    float calcularSubtotalRepuestos() const;

    // calcularTotal: subtotal + mano de obra. El total nunca se guarda: se
    // calcula con los precios historicos de las lineas.
    float calcularTotal() const;

    // --- Cambios de estado (no hay setter de estado: solo estas transiciones) ---

    // cerrar: ABIERTA -> CERRADA con su mano de obra y fecha de cierre.
    // OK; ERROR_ESTADO_INVALIDO; ERROR_DATO_INVALIDO (mano de obra < 0);
    // ERROR_ORDEN_VACIA (sin lineas y mano de obra 0).
    Resultado cerrar(float manoObra, const char* fechaCierre);

    // anular: ABIERTA o CERRADA -> ANULADA. false si ya estaba ANULADA.
    // (Devolver el stock es otra regla: toca repuestos, va en OperacionesOrdenes.)
    bool anular();

    // estaCompleto: vehiculo y mecanico con ID, fecha de apertura real, falla
    // no vacia, estado conocido, 0 a 15 lineas y mano de obra >= 0.
    bool estaCompleto() const;

    // tamano: bytes que ocupa en disco (464).
    static int tamano();

private:
    void cambiarEstado(const char* nuevoEstado);

    // Interfaz minima de GestorArchivos
    void asignarId(int nuevoId);
    void registrarCreacion(time_t momento);
    void registrarModificacion(time_t momento);
    void marcarEliminado();

    int id;
    int idVehiculo;                         // se relacionan por ID, nunca por puntero
    int idMecanico;
    char fechaApertura[TAM_FECHA];          // AAAA-MM-DD
    char fechaCierre[TAM_FECHA];            // vacia mientras la orden este ABIERTA
    char estado[TAM_ESTADO];                // "ABIERTA", "CERRADA" o "ANULADA"
    char descripcionFalla[TAM_DESCRIPCION];
    int kilometrajeIngreso;
    float manoObra;
    DetalleOrden lineas[MAX_LINEAS];        // solo valen las primeras numLineas
    int numLineas;                          // de 0 a MAX_LINEAS
    bool eliminado;
    time_t fechaCreacion;
    time_t fechaUltimaModificacion;
};

// 4+4+4 = 12, +11+11+12+200 = 246 (+2) = 248, +4+4 = 256, +15*12 = 436, +4 = 440,
// +1 = 441 (+7) = 448, +8+8 = 464
static_assert(sizeof(OrdenServicio) == 464, "OrdenServicio debe medir 464 bytes, como en el Proyecto 2");
static_assert(std::is_trivially_copyable<OrdenServicio>::value, "OrdenServicio debe poder escribirse byte a byte");

#endif
