// Version del dia 2: solo Vehiculo. En el commit 5 se reemplaza por la version completa.
#include "../../vehiculos/Vehiculo.hpp"
#include "../../persistencia/GestorArchivos.hpp"
#include "../../persistencia/Rutas.hpp"
#include <iostream>

using namespace std;

int main() {
    int vehiculos = 0;
    GestorArchivos::recorrer<Vehiculo>(RUTA_VEHICULOS, [&](const Vehiculo& v) {
        cout << "  " << v.getId() << " " << v.getPlaca() << " " << v.getAnio()
             << (v.estaEliminado() ? " ELIMINADO" : "") << "\n";
        vehiculos++;
        return true;
    });
    cout << "Vehiculos leidos: " << vehiculos << "\n";
    cout << "Posicion calculada del vehiculo 5: byte " << GestorArchivos::posicion<Vehiculo>(5) << "\n";
    return 0;
}
