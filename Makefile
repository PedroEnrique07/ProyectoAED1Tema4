
CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -pedantic -O2
PYTHON := python3

PROGRAMA := rutas
FUENTE := src/main.cpp

.PHONY: all descargar preparar clean

all: $(PROGRAMA)

$(PROGRAMA): $(FUENTE)
	$(CXX) $(CXXFLAGS) $(FUENTE) -o $(PROGRAMA)

descargar:
	$(PYTHON) scripts/descargar_datos.py

preparar: descargar
	$(PYTHON) scripts/preprocesar_datos.py

clean:
	rm -f $(PROGRAMA)
	rm -f data/airports.graph
