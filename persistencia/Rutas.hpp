#ifndef RUTAS_HPP
#define RUTAS_HPP

// Rutas.hpp
// Donde esta cada archivo, relativo a la carpeta desde la que se corre el
// programa. Son las mismas rutas del Proyecto 2, por eso los .bin de esa fase
// se abren sin moverlos.
//
// Las usan los modulos de operaciones para decirle al GestorArchivos en que
// archivo trabajar (el gestor no sabe que archivo es de que entidad).
// Son const en un .hpp: cada .cpp que lo incluye tiene su copia interna y el
// enlazador no se queja de definiciones repetidas.

const char RUTA_DATOS[] = "datos";
const char RUTA_TALLER[] = "datos/taller.bin";
const char RUTA_VEHICULOS[] = "datos/vehiculos.bin";
const char RUTA_MECANICOS[] = "datos/mecanicos.bin";
const char RUTA_REPUESTOS[] = "datos/repuestos.bin";
const char RUTA_ORDENES[] = "datos/ordenes.bin";

#endif
