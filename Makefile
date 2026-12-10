# Makefile del Taller Mecanico - Proyecto 3
#
#   make          compila todo (solo lo que cambio)
#   make clean    borra los .o, los .d y el ejecutable
#   make run      compila y ejecuta
#
# Cada .cpp se compila por separado a su .o dentro de obj/ (misma estructura de
# carpetas) y al final se enlazan todos los .o en el ejecutable "tallermecanico".

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra
# -MMD -MP: al compilar cada .cpp, g++ escribe un .d con la lista de .hpp que
# incluyo. Asi make sabe que si cambia Vehiculo.hpp hay que recompilar todos
# los .cpp que lo incluyen, y si cambia solo Repuesto.cpp, solo ese.
DEPFLAGS := -MMD -MP

# No se llama "taller" porque ya existe la carpeta taller/ (la pide el enunciado)
# y el enlazador no puede crear un archivo con el nombre de una carpeta.
EJECUTABLE := tallermecanico
LDFLAGS    := -static-libgcc -static-libstdc++
OBJDIR     := obj

# Todos los .cpp del proyecto (main.cpp + los de cada carpeta de dominio)
CARPETAS := taller vehiculos mecanicos repuestos ordenes reportes mantenimiento \
            persistencia interfaz utilidades
FUENTES  := main.cpp $(foreach c,$(CARPETAS),$(wildcard $(c)/*.cpp))
OBJETOS  := $(patsubst %.cpp,$(OBJDIR)/%.o,$(FUENTES))
DEPENDENCIAS := $(OBJETOS:.o=.d)

.PHONY: all clean run

all: $(EJECUTABLE)

# Enlace: depende de todos los .o. Si alguno cambio, se vuelve a enlazar.
$(EJECUTABLE): $(OBJETOS)
	$(CXX) $(CXXFLAGS) $(OBJETOS) -o $@ $(LDFLAGS)

# Compilacion de un .cpp a su .o. "| $(@D)" crea la carpeta de obj/ si falta
# sin que cambiar la fecha de la carpeta obligue a recompilar.
$(OBJDIR)/%.o: %.cpp | $(OBJDIR)
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

$(OBJDIR):
	@mkdir -p $(OBJDIR)

run: $(EJECUTABLE)
	./$(EJECUTABLE)

clean:
	rm -rf $(OBJDIR) $(EJECUTABLE) $(EJECUTABLE).exe

# Las dependencias de headers que genero -MMD (el "-" ignora si aun no existen)
-include $(DEPENDENCIAS)
