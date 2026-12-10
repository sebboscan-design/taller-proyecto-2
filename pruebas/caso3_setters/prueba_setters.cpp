// Caso de Uso 3 a nivel de clase: los setters rechazan y el objeto conserva su valor.
// No abre archivos ni usa la Interfaz: prueba solo las clases de entidad.
//
// Compilar (desde la carpeta del proyecto):
//   g++ -std=c++17 -Wall -Wextra pruebas/caso3_setters/prueba_setters.cpp vehiculos/Vehiculo.cpp
//       repuestos/Repuesto.cpp utilidades/Validaciones.cpp utilidades/Formatos.cpp -o prueba_setters
// Correr:  ./prueba_setters

#include "../../vehiculos/Vehiculo.hpp"
#include "../../repuestos/Repuesto.hpp"
#include <iostream>

using namespace std;

int main() {
    Vehiculo v("AB123CD", "Toyota", "Corolla", 2015, 46000, "Maria Gonzalez", "V-12345678", "0414-1112233");
    cout << "Anio inicial: " << v.getAnio() << "\n";

    bool aceptado = v.setAnio(1900);
    cout << "setAnio(1900) -> " << (aceptado ? "aceptado" : "RECHAZADO") << "\n";
    cout << "Anio despues: " << v.getAnio() << " (conserva el anterior)\n";

    aceptado = v.setKilometraje(1000);
    cout << "setKilometraje(1000) con 46000 actuales -> " << (aceptado ? "aceptado" : "RECHAZADO") << "\n";
    cout << "Kilometraje despues: " << v.getKilometraje() << "\n";

    Repuesto r("TST-000", "Repuesto de prueba", "Generica", 0, 5, 1);
    cout << "Repuesto con precio 0 -> estaCompleto() = " << (r.estaCompleto() ? "true" : "false")
         << " (OperacionesRepuestos::registrar lo rechaza antes de abrir el archivo)\n";

    Repuesto bueno("TST-001", "Repuesto de prueba", "Generica", 10, 5, 1);
    aceptado = bueno.setPrecio(0);
    cout << "setPrecio(0) sobre un repuesto de 10.00 -> " << (aceptado ? "aceptado" : "RECHAZADO")
         << ", precio sigue en " << bueno.getPrecio() << "\n";
    return 0;
}
