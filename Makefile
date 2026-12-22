
CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -O2
PYTHON := python3

PROGRAMA := rutas
FUENTE := src/main.cpp

.PHONY: all clean

all:
	$(PYTHON) scripts/descargar_datos.py
	$(PYTHON) scripts/preprocesar_datos.py
	$(MAKE) $(PROGRAMA)

$(PROGRAMA): $(FUENTE)
	$(CXX) $(CXXFLAGS) $(FUENTE) -o $(PROGRAMA)

clean:
	rm -f $(PROGRAMA)
	rm -f data/airports.graph
