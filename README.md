# Rutas aéreas de menor distancia con OpenFlights

Proyecto de AED1 que utiliza la red de conexiones aéreas de OpenFlights para calcular la ruta de menor distancia entre dos aeropuertos mediante el algoritmo de Dijkstra implementado en C++.

La red se modela como un grafo dirigido y ponderado. Cada vértice representa un aeropuerto y cada arco representa una conexión aérea entre dos aeropuertos. El peso de cada arco es la distancia geográfica en kilómetros, calculada a partir de las coordenadas de ambos aeropuertos.

El grafo se almacena mediante listas de adyacencia. Los códigos IATA permiten identificar los aeropuertos de origen y destino.

## Requisitos

- Linux, macOS o WSL con `g++` y `make`.
- Python 3 y `pip`.
- Conexión a Internet para descargar los datos de OpenFlights.

## Instalación

Clona el repositorio y accede a la carpeta del proyecto:

```bash
git clone https://github.com/PedroEnrique07/ProyectoAED1Tema4.git
cd ProyectoAED1Tema4
```

Crea y activa un entorno virtual e instala las dependencias necesarias:

```bash
python3 -m venv .venv
source .venv/bin/activate
python -m pip install --upgrade pip
python -m pip install -r requirements.txt
```

## Preparar y compilar el proyecto

Con el entorno virtual activado, ejecuta:

```bash
make
```

Este comando realiza automáticamente los siguientes pasos:

1. Descarga los archivos `airports.dat` y `routes.dat` de OpenFlights.
2. Procesa los datos y genera `data/airports.graph`, el fichero de texto que lee el programa C++.
3. Compila el programa y genera el ejecutable `rutas`.

Los datos utilizados son históricos y corresponden a las versiones disponibles de OpenFlights, por lo que no representan necesariamente las conexiones aéreas actuales.

## Calcular una ruta

Ejecuta el programa:

```bash
./rutas
```

El programa solicita los códigos IATA de los aeropuertos de origen y destino. A continuación, calcula la ruta de menor distancia mediante Dijkstra y muestra los aeropuertos recorridos y la distancia total en kilómetros.

## Ver la ruta en un mapa

Añade `--mapa` al ejecutar el programa:

```bash
./rutas --mapa
```

El programa genera `ruta.html`, que representa la ruta calculada sobre un mapa interactivo utilizando [Leaflet](https://leafletjs.com/). Se muestran los aeropuertos del recorrido y las conexiones entre ellos.

El archivo se abre automáticamente en el navegador. Si no se abre, puedes abrir `ruta.html` manualmente.

## Medir tiempos de ejecución

Para realizar las mediciones de Dijkstra:

```bash
python scripts/medir_tiempos.py
```

El script ejecuta el algoritmo varias veces para distintas parejas de aeropuertos y calcula la media, el mínimo, el máximo y la desviación típica de los tiempos obtenidos.

## Estructura

- `src/main.cpp`: clase `Grafo`, representación mediante listas de adyacencia y algoritmo de Dijkstra.
- `scripts/descargar_datos.py`: descarga los datos de OpenFlights.
- `scripts/preprocesar_datos.py`: procesa los datos y genera el grafo.
- `scripts/medir_tiempos.py`: realiza las mediciones de tiempos de ejecución.
- `Makefile`: automatiza la descarga, el procesamiento de los datos y la compilación.
- `requirements.txt`: dependencias de Python.