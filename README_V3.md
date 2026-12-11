# Sistema de gestión de taller - Proyecto 3

Proyecto 3 de Programación 2 (2026-C) - POO y modularización.

## Integrantes

- Sebastián Boscán - C.I. 32.741.341
- Camila Velásquez - C.I. 33.319.134

## De qué trata

Es el mismo sistema del Proyecto 2, con los mismos menús, los mismos mensajes y los mismos archivos `.bin`. Lo que cambió es **cómo está organizado el código**:

| Antes (P2) | Ahora (P3) |
|---|---|
| `struct` con campos públicos en `estructuras.hpp` | Una `class` por entidad con atributos privados, getters, setters con validación y `static_assert` |
| Cinco funciones de archivo copiadas cuatro veces (`guardarVehiculoNuevo`, `guardarMecanicoNuevo`...) | Un solo `GestorArchivos` con templates |
| Funciones sueltas en `logica/` | Un módulo `Operaciones...` por dominio |
| Menús repartidos en `presentacion/` y `main.cpp` | Una clase `Interfaz` |
| Un comando `g++` largo | `Makefile` con compilación incremental |

Los `.bin` de la carpeta `datos/` son exactamente los que entregamos en el Proyecto 2 (comprobado con `sha256sum` antes y después de correr las pruebas del P3).

## 1. Estructura de carpetas y responsabilidad de cada módulo

```
TallerMecanico_v3/
├── taller/          Taller (entidad) + OperacionesTaller (arranque, taller.bin)
├── vehiculos/       Vehiculo + OperacionesVehiculos
├── mecanicos/       Mecanico + OperacionesMecanicos
├── repuestos/       Repuesto + OperacionesRepuestos
├── ordenes/         OrdenServicio + DetalleOrden + OperacionesOrdenes
├── reportes/        OperacionesReportes (los 3 reportes)
├── mantenimiento/   OperacionesMantenimiento (integridad y backup)
├── persistencia/    GestorArchivos (templates), ArchivoHeader, Rutas
├── interfaz/        Interfaz: un .hpp y 9 .cpp (uno por menú + arranque, entrada y comunes)
├── utilidades/      Validaciones, Formatos, Resultado, ListaResultados
├── main.cpp
├── Makefile
├── README_V3.md     (este archivo)
├── README_V2.md     (el del Proyecto 2, se deja porque ahí están los tamaños originales)
├── datos/           los .bin del Proyecto 2, sin modificar
└── pruebas/         entradas y salidas del P2, regresión y casos de uso del P3
```

Agregamos dos carpetas que no están en la guía del enunciado: `reportes/` y `mantenimiento/`. Los reportes y la verificación de integridad leen **varios** dominios a la vez (vehículos, mecánicos, repuestos y órdenes) y no escriben nada. Si los metíamos en `ordenes/`, `OperacionesOrdenes` quedaba con dos responsabilidades (reglas que escriben y consultas que solo leen). El enunciado dice que la estructura es una guía mientras se mantenga la separación por dominio y la responsabilidad única, y así se mantiene.

| Módulo | Qué hace | Qué NO hace |
|---|---|---|
| Clases de entidad (`Vehiculo`, `Mecanico`, `Repuesto`, `OrdenServicio`, `DetalleOrden`, `Taller`) | Guardan sus datos privados y validan lo que depende solo de ellas (año 1950-2027, precio > 0, el km solo sube, máximo 15 líneas...) | No abren archivos, no usan `cin`/`cout`, no consultan otros registros |
| `Operaciones...` | Reglas que involucran varios registros o archivos: placa única, cédula única, cupo de 3 órdenes, no eliminar con órdenes, y las operaciones compuestas de órdenes | No usan `cin`/`cout`, no calculan offsets |
| `GestorArchivos` | Lee y escribe registros y headers para cualquier tipo | No sabe qué es una placa, un stock ni una orden ABIERTA |
| `Interfaz` | Menús, lectura de datos, mensajes y tablas | No abre archivos, no modifica registros |
| `Validaciones` | Forma de un dato: fecha, cédula, placa, especialidad, rango, texto vacío | No conoce entidades ni archivos |
| `Formatos` | Copiar texto sin desbordar, mayúsculas, búsqueda sin mayúsculas, fechas, recortar columnas | No conoce entidades ni archivos |
| `main.cpp` | Prepara los archivos y le da el control a `Interfaz` | No tiene menús, ni `switch`, ni reglas |

### Los tres niveles de validación

Cada regla está en un solo lugar:

| Nivel | Dónde | Ejemplo en el código |
|---|---|---|
| ¿Tiene la forma correcta? | `Validaciones` | `esPlacaValida`: 6 o 7 letras/números |
| ¿Tiene sentido para este registro? | setter / `estaCompleto()` de la entidad | `Vehiculo::setAnio`: entre `ANIO_MINIMO` (1950) y `ANIO_MAXIMO` (2027) |
| ¿Es válido respecto a los demás registros? | `Operaciones...` | `OperacionesVehiculos::registrar`: ningún otro vehículo **activo** tiene esa placa |

Las entidades llaman a `Validaciones` (no copian la regla): por ejemplo `Vehiculo::setCedulaPropietario` usa `Validaciones::esCedulaValida`. Y dentro de cada entidad, cuando un setter y `estaCompleto()` revisan lo mismo, la regla está en un método privado (`Vehiculo::esAnioValido`) que usan los dos.

## 2. Compilar y ejecutar

Hace falta `g++` con C++17 (por `<filesystem>`, que solo se usa para crear carpetas) y `make`.

```
make            # compila solo lo que cambió
make clean      # borra obj/ y el ejecutable
make run        # compila y ejecuta
./tallermecanico
```

En Windows se puede usar `make` desde Git Bash o MSYS2 (el Makefile usa `mkdir -p` y `rm -rf`). Si `make` no está, `mingw32-make` hace lo mismo desde esa terminal.

El ejecutable ahora se llama **`tallermecanico`** y no `taller`: el enunciado pide una carpeta `taller/` en la raíz, y el enlazador no puede crear un archivo con el mismo nombre que una carpeta (da `cannot open output file taller: Is a directory`). Por la misma razón el `.gitignore` del P2, que tenía la línea `taller`, se cambió: esa línea hacía que git ignorara la carpeta `taller/` completa.

Cómo funciona el Makefile:

- Cada `.cpp` se compila por separado a `obj/<carpeta>/<archivo>.o` y al final se enlazan todos.
- Con `-MMD -MP`, `g++` escribe al lado de cada `.o` un `.d` con los `.hpp` que incluyó. El Makefile los incluye, así que si cambia un `.hpp` se recompilan los `.cpp` que lo usan, y si cambia solo un `.cpp` se recompila solo ese.
- Compila con `-std=c++17 -Wall -Wextra` y no da ninguna advertencia.

## 3. Firmas públicas

Convención de todo el sistema:

- Los **setters** y las consultas que solo pueden salir bien o mal devuelven `bool`. Si devuelven `false` el objeto se queda como estaba.
- Lo que puede fallar por **varias causas** devuelve `Resultado` (el mismo enum del P2, en `utilidades/Resultado.hpp`), así la `Interfaz` sabe qué mensaje mostrar.
- Lo que se lee se deja en un parámetro por **referencia** (`Vehiculo& destino`), y los IDs nuevos también (`int& idNuevo`). En el P2 eran punteros; una referencia no puede ser nula, así que no hay que revisarla.
- Los getters de texto devuelven `const char*` apuntando al arreglo interno: se puede leer pero no modificar. Vale mientras el objeto exista.
- Las clases de operaciones, `GestorArchivos`, `Validaciones` y `Formatos` tienen el constructor borrado (`= delete`): solo tienen métodos estáticos.

### Entidades

Todas tienen además `static int tamano()` y los dos `static_assert` al final de su `.hpp`.

```cpp
class Vehiculo {
public:
    static const int ANIO_MINIMO = 1950, ANIO_MAXIMO = 2027;
    Vehiculo();
    Vehiculo(const char* placa, const char* marca, const char* modelo, int anio, int kilometraje,
             const char* nombrePropietario, const char* cedulaPropietario, const char* telefonoPropietario);
    int getId() const;            const char* getPlaca() const;
    const char* getMarca() const; const char* getModelo() const;
    int getAnio() const;          int getKilometraje() const;
    const char* getNombrePropietario() const; const char* getCedulaPropietario() const;
    const char* getTelefonoPropietario() const;
    bool estaEliminado() const;   time_t getFechaCreacion() const; time_t getFechaUltimaModificacion() const;
    bool setMarca(const char*);   bool setModelo(const char*);   bool setAnio(int);
    bool setKilometraje(int);     // solo acepta >= al actual
    bool setNombrePropietario(const char*); bool setCedulaPropietario(const char*);
    bool setTelefonoPropietario(const char*);
    bool estaCompleto() const;
    static int tamano();          // 288
};

class Mecanico {
public:
    Mecanico();
    Mecanico(const char* nombre, const char* cedula, const char* especialidad, const char* fechaIngreso);
    int getId() const; const char* getNombre() const; const char* getCedula() const;
    const char* getEspecialidad() const; const char* getFechaIngreso() const;
    bool estaEliminado() const;   // true = dado de baja
    time_t getFechaCreacion() const; time_t getFechaUltimaModificacion() const;
    bool setNombre(const char*);  bool setEspecialidad(const char*);
    bool estaCompleto() const;
    static int tamano();          // 176
};

class Repuesto {
public:
    Repuesto();
    Repuesto(const char* codigo, const char* nombre, const char* marca, float precio, int stock, int stockMinimo);
    int getId() const; const char* getCodigo() const; const char* getNombre() const; const char* getMarca() const;
    float getPrecio() const; int getStock() const; int getStockMinimo() const; bool estaEliminado() const;
    time_t getFechaCreacion() const; time_t getFechaUltimaModificacion() const;
    bool setNombre(const char*); bool setMarca(const char*); bool setPrecio(float); bool setStockMinimo(int);
    bool aumentarStock(int cantidad);          // false si cantidad <= 0
    Resultado descontarStock(int cantidad);    // OK, ERROR_DATO_INVALIDO o ERROR_STOCK_INSUFICIENTE
    bool tieneBajoStock() const;
    bool estaCompleto() const;
    static int tamano();          // 208
};

class DetalleOrden {
public:
    DetalleOrden();
    DetalleOrden(int idRepuesto, int cantidad, float precioUnitario);
    int getIdRepuesto() const; int getCantidad() const; float getPrecioUnitario() const;
    bool sumarCantidad(int unidades);
    float calcularTotal() const;
    bool estaCompleto() const;
    static int tamano();          // 12
};

class OrdenServicio {
public:
    static const int MAX_LINEAS = 15;
    static constexpr const char* ESTADO_ABIERTA = "ABIERTA";  // y ESTADO_CERRADA, ESTADO_ANULADA
    OrdenServicio();
    OrdenServicio(int idVehiculo, int idMecanico, const char* fechaApertura,
                  const char* descripcionFalla, int kilometrajeIngreso);
    int getId() const; int getIdVehiculo() const; int getIdMecanico() const;
    const char* getFechaApertura() const; const char* getFechaCierre() const; const char* getEstado() const;
    const char* getDescripcionFalla() const; int getKilometrajeIngreso() const; float getManoObra() const;
    int getNumLineas() const; DetalleOrden getLinea(int posicion) const; bool estaEliminado() const;
    time_t getFechaCreacion() const; time_t getFechaUltimaModificacion() const;
    bool estaAbierta() const; bool estaCerrada() const; bool estaAnulada() const;
    int buscarLinea(int idRepuesto) const;
    bool contieneRepuesto(int idRepuesto) const;
    int unidadesDeRepuesto(int idRepuesto) const;
    Resultado agregarLinea(int idRepuesto, int cantidad, float precioActual);
    Resultado quitarLinea(int idRepuesto, int& unidadesQuitadas);
    float calcularSubtotalRepuestos() const;
    float calcularTotal() const;
    Resultado cerrar(float manoObra, const char* fechaCierre);
    bool anular();
    bool estaCompleto() const;
    static int tamano();          // 464
};

class Taller {
public:
    Taller();
    Taller(const char* nombre, const char* rif, const char* direccion, const char* telefono);
    const char* getNombre() const; const char* getRif() const; const char* getDireccion() const;
    const char* getTelefono() const; time_t getFechaCreacion() const; time_t getFechaUltimaModificacion() const;
    bool setNombre(const char*); bool setDireccion(const char*); bool setTelefono(const char*);
    bool estaCompleto() const;
    static int tamano();          // 360
};
```

Atributos sin setter público y por qué: el **ID** (lo da el header y dice la posición en el archivo), la **placa** y el **código** (identifican al registro y son la clave de búsqueda), la **cédula** del mecánico y el **RIF** (identifican a una persona o empresa), la **fecha de ingreso** (un hecho que ya pasó), las **fechas de creación/modificación** (las pone el gestor), el **precio unitario** de una línea (es el precio histórico) y el **estado** de la orden (solo cambia con `cerrar()` y `anular()`, nunca a mano). El **stock** tampoco tiene `setStock`: solo se mueve con `aumentarStock` y `descontarStock`, así no se puede inventar stock sin una entrada o una devolución.

### Constructor con datos y `estaCompleto()`

El constructor con datos **guarda lo que recibe** (cortando los textos al tamaño del arreglo y pasando placa, código y especialidad a mayúsculas). No llama a los setters. La razón: un constructor no puede devolver "rechazado", y si llamara a `setKilometraje(-5)` el setter lo rechazaría, el campo quedaría en 0 y el vehículo se registraría con 0 km sin avisar, cuando el P2 daba error. Por eso las operaciones preguntan `estaCompleto()` antes de guardar, y `estaCompleto()` usa las mismas reglas que los setters.

### Operaciones por dominio

```cpp
class OperacionesTaller {
    static Resultado prepararArchivos();
    static bool tallerRegistrado();
    static Resultado registrar(Taller datos);
    static Resultado obtener(Taller& destino);
    static const char* archivoConError();
};

class OperacionesVehiculos {
    static Resultado registrar(Vehiculo datos, int& idNuevo);
    static Resultado obtenerPorId(int id, Vehiculo& destino);
    static Resultado obtenerPorPlaca(const char* placa, Vehiculo& destino);
    static Resultado buscarPorPropietario(const char* texto, ListaResultados<Vehiculo>& resultado);
    static Resultado listar(ListaResultados<Vehiculo>& resultado);
    static Resultado actualizar(int id, const char* marca, const char* modelo, int anio,
                                const char* nombrePropietario, const char* cedulaPropietario,
                                const char* telefonoPropietario);
    static Resultado eliminar(int id, int& ordenesEncontradas);
    static long posicionEnArchivo(int id);
    static int tamanoHeader();
};

class OperacionesMecanicos {
    static Resultado registrar(Mecanico datos, int& idNuevo);
    static Resultado obtenerPorId(int id, Mecanico& destino);
    static Resultado listar(ListaResultados<FilaMecanico>& resultado);
    static Resultado darDeBaja(int id, int& ordenesAbiertas);
};

class OperacionesRepuestos {
    static Resultado registrar(Repuesto datos, int& idNuevo);
    static Resultado obtenerPorId(int id, Repuesto& destino);
    static Resultado obtenerPorCodigo(const char* codigo, Repuesto& destino);
    static Resultado buscar(const char* texto, ListaResultados<Repuesto>& resultado);
    static Resultado listar(ListaResultados<Repuesto>& resultado);
    static Resultado registrarEntrada(int idRepuesto, int cantidad);
    static Resultado cambiarPrecio(int idRepuesto, float nuevoPrecio);
    static Resultado eliminar(int idRepuesto);
};

class OperacionesOrdenes {
    static const int MAX_ABIERTAS_POR_MECANICO = 3;
    static Resultado abrir(int idVehiculo, int idMecanico, int kilometrajeIngreso,
                           const char* descripcionFalla, int& idNuevaOrden);
    static Resultado agregarRepuesto(int idOrden, int idRepuesto, int cantidad);
    static Resultado quitarRepuesto(int idOrden, int idRepuesto);
    static Resultado cerrar(int idOrden, float manoObra);
    static Resultado anular(int idOrden);
    static Resultado obtenerPorId(int id, OrdenServicio& destino);
    static Resultado listar(ListaResultados<OrdenServicio>& resultado);
    static Resultado listarPorEstado(const char* estado, ListaResultados<OrdenServicio>& resultado);
    static Resultado listarPorVehiculo(int idVehiculo, ListaResultados<OrdenServicio>& resultado);
    static Resultado buscarAbiertaDeVehiculo(int idVehiculo, int& idOrden);
    static int contarDeVehiculo(int idVehiculo);
    static int contarAbiertasDeMecanico(int idMecanico);
    static int contarConRepuesto(int idRepuesto);
};

class OperacionesReportes {
    static Resultado historialVehiculo(const char* placa, Vehiculo& vehiculo,
                                       ListaResultados<OrdenServicio>& ordenes, float& totalFacturado);
    static Resultado repuestosMasUtilizados(TopRepuestos& top);
    static Resultado facturacionPorMecanico(ListaResultados<FilaFacturacion>& resultado);
};

class OperacionesMantenimiento {
    static Resultado verificarIntegridad(ReporteIntegridad& reporte);
    static Resultado crearBackup(char* rutaCreada, int tamanoRuta);
};
```

Las cuatro listas del P2 (`ListaVehiculos`, `ListaMecanicos`, `ListaRepuestos`, `ListaOrdenes`) eran el mismo struct con otro tipo adentro, así que se cambiaron por un template `ListaResultados<T>` (máximo `MAX_RESULTADOS = 20`, igual que en el P2, con `agregar`, `obtener`, `getCantidad` y `hayMas`). `ListaMecanicos` tenía además un arreglo paralelo de órdenes abiertas; ahora es `ListaResultados<FilaMecanico>`, donde cada fila trae el mecánico y su número.

### Persistencia

```cpp
class GestorArchivos {
    // no template (GestorArchivos.cpp)
    static void anotarError(const char* ruta);          static const char* ultimoArchivoConError();
    static bool crearCarpeta(const char* ruta);         static bool existe(const char* ruta);
    static bool copiarArchivo(const char* origen, const char* destino);
    static bool inicializar(const char* ruta);
    static bool leerHeader(const char* ruta, ArchivoHeader& destino);
    static bool actualizarHeader(const char* ruta, const ArchivoHeader& header);
    static int contarActivos(const char* ruta);         static int totalRegistros(const char* ruta);
    static int tamanoHeader();
    // templates (implementados en GestorArchivos.hpp)
    template <typename T> static long posicion(int id);
    template <typename T> static bool guardar(const char* ruta, T& registro);
    template <typename T> static ResultadoArchivo leerPorId(const char* ruta, int id, T& destino);
    template <typename T> static bool sobrescribir(const char* ruta, T& registro);
    template <typename T> static bool marcarEliminado(const char* ruta, int id);
    template <typename T, typename Visitante> static bool recorrer(const char* ruta, Visitante visitar);
    template <typename T> static int registrosReales(const char* ruta);
    template <typename T> static bool leerCrudo(const char* ruta, int indice, T& destino);
    template <typename T> static bool crearUnico(const char* ruta, T& registro);
    template <typename T> static bool leerUnico(const char* ruta, T& destino);
};
```

Con esto guardar cualquier entidad es una llamada: `GestorArchivos::guardar(RUTA_VEHICULOS, vehiculo)`. El compilador deduce `T` del segundo parámetro.

`recorrer` es el recorrido genérico: abre el archivo una vez, lee los registros uno detrás de otro y por cada uno llama a una función que le pasan (en las operaciones son *lambdas*). Si la función devuelve `false` se deja de leer. Así las búsquedas por placa, código o nombre no repiten el ciclo de lectura:

```cpp
GestorArchivos::recorrer<Vehiculo>(RUTA_VEHICULOS, [&](const Vehiculo& actual) {
    if (!actual.estaEliminado() && strcmp(actual.getPlaca(), buscada) == 0) {
        destino = actual;
        encontrado = true;
        return false; // ya está, no sigue leyendo
    }
    return true;
});
```

## 4. La interfaz mínima que `GestorArchivos` le exige a todo `T`

| Método | Quién lo usa | Por qué hace falta |
|---|---|---|
| `static int tamano()` | todas | cuántos bytes leer o escribir, y cuánto se multiplica en `posicion` |
| `int getId() const` | `guardar`, `sobrescribir` | saber en qué posición escribir |
| `void asignarId(int)` | `guardar` | ponerle el `proximoID` del header |
| `void registrarCreacion(time_t)` | `guardar`, `crearUnico` | poner `fechaCreacion` y `fechaUltimaModificacion` |
| `void registrarModificacion(time_t)` | `sobrescribir` | actualizar `fechaUltimaModificacion` |
| `bool estaEliminado() const` | `guardar`, `marcarEliminado` | no guardar como nuevo algo eliminado (el header contaría un activo que no es) y no descontar dos veces |
| `void marcarEliminado()` | `marcarEliminado` | el borrado lógico |

`Vehiculo`, `Mecanico`, `Repuesto` y `OrdenServicio` tienen los siete con el mismo nombre y la misma forma. `Taller` (archivo sin header y de un solo registro) solo necesita `tamano()` y `registrarCreacion()`, que son los que usan `crearUnico` y `leerUnico`.

`asignarId`, `registrarCreacion`, `registrarModificacion` y `marcarEliminado` son **privados**. Si fueran públicos, cualquiera podría cambiar el ID o las fechas, y el enunciado dice que el ID no debe tener setter público. Cada entidad declara `friend class GestorArchivos;`, que deja que solo esa clase los llame. `friend` no agrega bytes ni afecta `is_trivially_copyable`.

Si a una clase le faltara uno de esos métodos, el error sale al compilar la primera vez que se usa el template con ella (por ejemplo `'class X' has no member named 'asignarId'`).

## 5. Dónde viven las reglas de las líneas de la orden (sección 3.3)

En la clase **`OrdenServicio`**. Nuestro diseño del P2 guarda las 15 líneas dentro del propio registro de la orden (`DetalleOrden lineas[15]` + `numLineas`), así que la orden tiene todas sus líneas a la vista con un solo `read`. Por eso puede encargarse ella sola de:

- `agregarLinea`: si el repuesto ya está suma las unidades y **conserva el precio que tenía**; si no está y ya hay 15, devuelve `ERROR_LIMITE_LINEAS`.
- `quitarLinea`: corre las líneas de después para tapar el hueco, resta `numLineas` y deja la última en cero.
- `calcularSubtotalRepuestos` y `calcularTotal`: con el `precioUnitario` guardado en cada línea (precio histórico). El total nunca se guarda.
- Que las líneas solo cambian si la orden está ABIERTA.

Lo que **no** puede hacer la orden es saber si el repuesto existe o si hay stock, porque eso está en otro archivo. Eso lo hace `OperacionesOrdenes::agregarRepuesto`, que lee el repuesto, prueba `repuesto.descontarStock(cantidad)` y `orden.agregarLinea(...)` sobre las copias en memoria, y solo si las dos salen bien escribe (primero el stock y después la orden, el mismo orden del P2).

Si hubiéramos usado un `detalles.bin` aparte (la alternativa que descartamos en el P2), la orden no podría ver sus líneas y las reglas tendrían que ir en `OperacionesOrdenes`.

## 6. Casos de uso

### Caso 1: compatibilidad con los datos del Proyecto 2

`pruebas/caso1_compatibilidad/`: con los `.bin` del P2 sin tocar se listan vehículos, mecánicos, repuestos y órdenes, y se muestra el detalle de la orden #2 (15 líneas): precios, subtotal 494.00, mano de obra 60.00 y total 554.00, igual que en el P2. `verificar_lectura.cpp` hace lo mismo sin menús (solo clases + `GestorArchivos`). El `sha256sum` de los cinco `.bin` es el mismo antes y después.

### Caso 2: regresión contra el Proyecto 2

`bash pruebas/regresion.sh` (o `pruebas/regresion.ps1` en PowerShell) corre el P3 con las 14 entradas del P2 en una carpeta temporal y compara con `diff`. Resultado (`pruebas/regresion/resultado_diff.txt`):

| Casos | Diferencias |
|---|---|
| 1a, 1b, 2, 5b, 7b | ninguna |
| 3a, 3b, 4a, 4b, 7a | 1 línea |
| 3c, 5a | 2 líneas |
| 6 | 3 líneas |
| 8 | 12 líneas |

**Todas** las diferencias son fechas, y se justifican así:

1. `Apertura:` y `Cierre:` de las órdenes, y la columna APERTURA de los listados: el sistema guarda la fecha del día en que se abre o se cierra la orden (`Formatos::fechaActual`). Las salidas del P2 se generaron el 2026-11-14 y la regresión se corrió otro día.
2. `Backup creado en la carpeta: backup_AAAA-MM-DD_HH-MM` (caso 7a): el nombre lleva la fecha y la hora en que se crea.

El script también compara cambiando toda fecha por `FECHA`, y así los 14 casos salen **iguales**. Además lo comprobamos fijando el reloj de la computadora en el 2026-11-14 13:45 al correr las pruebas: las 14 salidas fueron idénticas byte por byte a las del P2, y los cinco `.bin` que quedan al final también.

### Caso 3: setters que protegen el objeto

`pruebas/caso3_setters/`: actualizar el año de AB123CD a 1900 da `ERROR: Datos no validos (anio entre 1950 y 2027...)` y al buscarlo sigue con 2015. Registrar un repuesto con precio 0 da error, `repuestos.bin` sigue midiendo 3344 bytes y su sha256 no cambia (no se escribió nada). `prueba_setters.cpp` prueba lo mismo directo sobre las clases.

### Caso 4: la compatibilidad se protege sola

Agregando temporalmente `std::string notas;` al final de `Vehiculo` (`pruebas/caso4_static_assert/error_compilacion.txt`):

```
vehiculos/Vehiculo.hpp:106:32: error: static assertion failed: Vehiculo debe medir 288 bytes, como en el Proyecto 2
vehiculos/Vehiculo.hpp:106:32: note: the comparison reduces to '(320 == 288)'
vehiculos/Vehiculo.hpp:107:53: error: static assertion failed: Vehiculo debe poder escribirse byte a byte
```

Fallan los dos: `std::string` mide 32 bytes en g++ (288 + 32 = 320) y no es trivialmente copiable. Se revirtió el cambio.

### Caso 5: compilación incremental

`pruebas/caso5_make_incremental/registro_make.txt`: después de `make clean` y `make` (26 `.cpp`), se modifica solo `repuestos/Repuesto.cpp` y `make` recompila únicamente ese archivo y vuelve a enlazar. Un segundo `make` dice `Nothing to be done`. Si en cambio se toca `Repuesto.hpp`, se recompilan los 8 `.cpp` que lo incluyen.

### Caso 6: las utilidades no se instancian

`Validaciones v;` en `main.cpp` (`pruebas/caso6_validaciones/error_compilacion.txt`):

```
main.cpp:11:18: error: use of deleted function 'Validaciones::Validaciones()'
utilidades/Validaciones.hpp:16:5: note: declared here
```

El constructor está declarado `Validaciones() = delete;`. Lo mismo pasa con `Formatos`. Se revirtió el cambio.

## 7. Preguntas de análisis

**1. ¿Por qué los métodos template deben implementarse en el .hpp? Muevan uno a un .cpp, compilen, y expliquen el error que obtuvieron.**

Movimos el cuerpo de `GestorArchivos::guardar` a `GestorArchivos.cpp` y dejamos en el `.hpp` solo la declaración. Todo compiló, pero el enlace falló (`pruebas/analisis/pregunta1_template_en_cpp.txt`):

```
OperacionesVehiculos.cpp:(.text+0xa1): undefined reference to `bool GestorArchivos::guardar<Vehiculo>(char const*, Vehiculo&)'
OperacionesMecanicos.cpp:(.text+0x141): undefined reference to `bool GestorArchivos::guardar<Mecanico>(char const*, Mecanico&)'
OperacionesRepuestos.cpp:(.text+0xa1): undefined reference to `bool GestorArchivos::guardar<Repuesto>(char const*, Repuesto&)'
OperacionesOrdenes.cpp:(.text+0x268): undefined reference to `bool GestorArchivos::guardar<OrdenServicio>(char const*, OrdenServicio&)'
collect2: error: ld returned 1 exit status
```

Un template no es código todavía, es un molde. El compilador fabrica `guardar<Vehiculo>` recién cuando ve una llamada con `Vehiculo`, y para fabricarla necesita ver el cuerpo **en ese mismo .cpp**. Cada `.cpp` se compila por separado: cuando compila `OperacionesVehiculos.cpp` ve la llamada pero no el cuerpo (está en otro `.cpp`), así que deja un "esto lo debe tener otro". Cuando compila `GestorArchivos.cpp` ve el cuerpo pero nadie le pide `Vehiculo` ahí, así que no fabrica nada. Al enlazar nadie tiene `guardar<Vehiculo>` y sale `undefined reference`. Con el cuerpo en el `.hpp`, cada `.cpp` que lo incluye ve el molde y fabrica la versión que necesita.

**2. Además del std::string del Caso de Uso 4, encuentren otros dos cambios en una clase de entidad que hagan fallar el static_assert de trivialmente copiable. ¿Qué le pasaría a read / write si esos cambios se permitieran?**

Los probamos en `Vehiculo` (registros en `pruebas/analisis/`):

- **Una función virtual** (`virtual void describir() const {}`): fallan los dos `static_assert`, el tamaño pasa a 296. El compilador agrega al principio del objeto un puntero oculto de 8 bytes (el puntero a la tabla de funciones virtuales). Con `write` ese puntero se iría al archivo, y es una dirección de memoria de esa ejecución (lo mismo que vimos con `DetalleOrden*` en la pregunta 1 del P2). Con `read` se pisaría el puntero bueno del objeto con uno viejo, y al llamar a la función virtual el programa saltaría a una dirección que ya no vale y se caería. Además todos los campos se correrían 8 bytes, así que los `.bin` del P2 se leerían mal (el `id` caería donde estaba el puntero).
- **Un destructor propio, aunque esté vacío** (`~Vehiculo() {}`): el tamaño sigue en 288, pero falla el de trivialmente copiable. Esto responde también la pregunta frecuente del enunciado: no hay que ponerle destructor a las entidades. Un destructor propio le dice al compilador que destruir el objeto hace algo, así que copiar sus bytes ya no garantiza un objeto válido. En la práctica, cuando una clase tiene destructor es porque maneja algo (por ejemplo memoria con `new`/`delete`): si `read` creara un objeto copiando bytes, el destructor liberaría un puntero que vino de otra ejecución, y si `write` y la copia original quedan vivas, se liberaría dos veces lo mismo.
- (Probamos también un **constructor de copia propio**: falla igual que el destructor, porque `write`/`read` copian los bytes sin llamarlo, así que lo que el constructor hiciera nunca pasaría.)

Un caso que **no** falla el de trivialmente copiable es un puntero (`char* notas;`): solo falla el de tamaño (296). Un puntero se copia byte a byte sin problema, el problema es que lo que se copia es una dirección, no el texto. Por eso hacen falta los dos `static_assert`.

**3. La regla "placa única entre los vehículos activos" no puede implementarse en el setter de Vehiculo. ¿Por qué? ¿Dónde la ubicaron?**

Porque para saber si una placa está repetida hay que mirar **los otros vehículos**, y un `Vehiculo` solo conoce sus propios datos. Para hacerlo en el setter, el vehículo tendría que abrir `vehiculos.bin` y recorrerlo, y una entidad no debe abrir archivos ni consultar otros registros. Además la regla depende del estado de los otros (la placa de un vehículo eliminado sí se puede volver a usar), y eso el vehículo no lo puede saber. Y en nuestro diseño la placa ni siquiera tiene setter, porque no cambia después de crearse.

La ubicamos en `OperacionesVehiculos::registrar`: después de `estaCompleto()` (que revisa la forma de la placa con `Validaciones::esPlacaValida`), llama a `obtenerPorPlaca`, que recorre el archivo con `GestorArchivos::recorrer<Vehiculo>` buscando esa placa entre los **activos**. Si la encuentra devuelve `ERROR_DUPLICADO` y no se escribe nada.

## 8. Tamaños (verificados en cada compilación)

Iguales a los del README_V2 (64 bits, `time_t` de 8 bytes):

| Clase | sizeof | Dónde está el `static_assert` |
|---|---|---|
| ArchivoHeader | 16 | `persistencia/ArchivoHeader.hpp` |
| Taller | 360 | `taller/Taller.hpp` |
| Vehiculo | 288 | `vehiculos/Vehiculo.hpp` |
| Mecanico | 176 | `mecanicos/Mecanico.hpp` |
| Repuesto | 208 | `repuestos/Repuesto.hpp` |
| DetalleOrden | 12 | `ordenes/DetalleOrden.hpp` |
| OrdenServicio | 464 | `ordenes/OrdenServicio.hpp` |

Pasar de `struct` a `class` no cambió ningún tamaño porque los atributos son los mismos, en el mismo orden y del mismo tipo, y todos están en la misma sección `private`. Los métodos no ocupan espacio en el objeto (están una sola vez en el programa) y las constantes `static const` tampoco.

Los constructores por defecto ponen en cero **todos** los bytes del objeto con `memset(static_cast<void*>(this), 0, sizeof(...))`, incluidos los de relleno, para que en el archivo no quede basura de memoria (como hacía el `memset` del P2). Sin el `static_cast<void*>`, `-Wall` avisa `-Wclass-memaccess` porque la clase ya no es un struct simple.
