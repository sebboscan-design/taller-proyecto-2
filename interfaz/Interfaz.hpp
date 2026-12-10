#ifndef INTERFAZ_HPP
#define INTERFAZ_HPP

// Interfaz.hpp
// Todo lo que el usuario ve y escribe: el ciclo principal, los menus, la
// lectura de datos y la presentacion de resultados. Es la UNICA clase que usa
// cin y cout.
//
// No abre archivos ni modifica registros: cada accion la delega en el modulo
// de operaciones que corresponde y, segun el Resultado que recibe, muestra el
// mensaje. Las reglas no estan aqui; si la Interfaz pregunta algo antes de
// llamar (por ejemplo estaAbierta()) es solo para no pedir datos de mas.
//
// La implementacion esta repartida en un .cpp por dominio (InterfazVehiculos.cpp,
// InterfazOrdenes.cpp...). Es la misma clase; se separa para que un cambio en
// el menu de repuestos solo recompile InterfazRepuestos.cpp.

#include "../taller/Taller.hpp"          // atributo "taller" (necesita el tipo completo)
#include "../utilidades/Resultado.hpp"

// Solo se usan por referencia en las firmas privadas
class Vehiculo;
class Repuesto;
class OrdenServicio;

class Interfaz {
public:
    Interfaz();

    // ejecutar: arranca el programa. "inicio" es lo que devolvio la preparacion
    // de archivos en main. Si fallo, muestra el error. Si es el primer arranque
    // pide los datos del taller. Despues corre el menu principal hasta que el
    // usuario salga. Devuelve el codigo de salida del programa (0 bien, 1 error).
    int ejecutar(Resultado inicio);

private:
    Taller taller; // datos del taller, para el titulo del menu principal

    // ---- Interfaz.cpp: arranque y menu principal ----
    bool pedirDatosTaller();
    void menuPrincipal();

    // ---- InterfazEntrada.cpp: lectura de datos ----
    // Todas leen lineas completas con getline (nunca cin >>), asi el programa
    // funciona igual a mano o con ./taller < pruebas/entrada.txt. Las que leen
    // datos devuelven false si escriben CANCELAR o si se acaba la entrada.
    bool leerEntero(const char* mensaje, int& destino);
    bool leerFlotante(const char* mensaje, float& destino);
    bool leerTexto(const char* mensaje, char* destino, int tamanoDestino);
    bool confirmar(const char* mensaje);
    int leerOpcion(const char* mensaje, int minimo, int maximo); // minimo - 1 si se acaba la entrada

    // ---- InterfazComunes.cpp: lo que usan todos los menus ----
    void mostrarErrorArchivo();
    void avisarSiHayMas(bool hayMas, int mostrados);
    void describirVehiculo(int id, char* destino, int tamano);
    void describirMecanico(int id, char* destino, int tamano);

    // ---- InterfazVehiculos.cpp ----
    void menuVehiculos();
    void menuRegistrarVehiculo();
    void menuBuscarVehiculo();
    void menuActualizarVehiculo();
    void menuEliminarVehiculo();
    void menuListarVehiculos();
    void mostrarVehiculo(const Vehiculo& vehiculo);

    // ---- InterfazMecanicos.cpp ----
    void menuMecanicos();
    void menuRegistrarMecanico();
    void menuBuscarMecanico();
    void menuListarMecanicos();
    void menuDarDeBajaMecanico();

    // ---- InterfazRepuestos.cpp ----
    void menuRepuestos();
    bool pedirRepuestoPorCodigo(Repuesto& destino);
    void menuRegistrarRepuesto();
    void menuBuscarRepuesto();
    void menuEntradaMercancia();
    void menuCambiarPrecio();
    void menuEliminarRepuesto();
    void menuListarRepuestos();
    void mostrarRepuesto(const Repuesto& repuesto);

    // ---- InterfazOrdenes.cpp ----
    void menuOrdenes();
    bool pedirOrden(const char* mensaje, OrdenServicio& orden);
    void avisarEstado(const OrdenServicio& orden);
    void menuAbrirOrden();
    void menuAgregarRepuestoOrden();
    void menuQuitarRepuestoOrden();
    void menuCerrarOrden();
    void menuAnularOrden();
    void menuVerDetalleOrden();
    void menuListarOrdenes();
    void imprimirEncabezadoOrdenes();
    void mostrarFilaOrden(const OrdenServicio& orden);
    void mostrarDetalleOrden(const OrdenServicio& orden);

    // ---- InterfazReportes.cpp ----
    void menuReportes();
    void menuHistorialVehiculo();
    void menuRepuestosMasUtilizados();
    void menuFacturacionPorMecanico();

    // ---- InterfazMantenimiento.cpp ----
    void menuMantenimiento();
    void menuVerificarIntegridad();
    void menuCrearBackup();
};

#endif
