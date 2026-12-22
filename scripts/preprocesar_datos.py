
import csv
import math
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DATA = ROOT / "data"

ARCHIVO_AEROPUERTOS = DATA / "airports.dat"
ARCHIVO_RUTAS = DATA / "routes.dat"
ARCHIVO_GRAFO = DATA / "airports.graph"

def calcular_distancia(lat1, lon1, lat2, lon2):
    radio_tierra = 6371.0

    lat1 = math.radians(lat1)
    lon1 = math.radians(lon1)
    lat2 = math.radians(lat2)
    lon2 = math.radians(lon2)

    diferencia_lat = lat2 - lat1
    diferencia_lon = lon2 - lon1

    a = (
        math.sin(diferencia_lat / 2) ** 2
        + math.cos(lat1) * math.cos(lat2)
        * math.sin(diferencia_lon / 2) ** 2
    )

    c = 2 * math.atan2(math.sqrt(a), math.sqrt(1 - a))

    return radio_tierra * c

def cargar_aeropuertos():
    aeropuertos = {}

    with ARCHIVO_AEROPUERTOS.open(
        "r", encoding="utf-8", newline=""
    ) as archivo:
        lector = csv.reader(archivo)

        for fila in lector:
            try:
                identificador = int(fila[0])
                codigo_iata = fila[4]
                latitud = float(fila[6])
                longitud = float(fila[7])

                if codigo_iata == "\\N":
                    codigo_iata = "SIN_IATA"

                aeropuertos[identificador] = (
                    latitud, longitud, codigo_iata
                )

            except (ValueError, IndexError):
                continue

    return aeropuertos

def cargar_rutas(aeropuertos):
    conexiones = set()

    with ARCHIVO_RUTAS.open(
        "r", encoding="utf-8", newline=""
    ) as archivo:
        lector = csv.reader(archivo)

        for fila in lector:
            try:
                origen = int(fila[3])
                destino = int(fila[5])

                if origen not in aeropuertos or destino not in aeropuertos:
                    continue

                conexiones.add((origen, destino))

            except (ValueError, IndexError):
                continue

    aristas = []

    for origen, destino in sorted(conexiones):
        lat1, lon1, _ = aeropuertos[origen]
        lat2, lon2, _ = aeropuertos[destino]

        distancia = calcular_distancia(lat1, lon1, lat2, lon2)

        aristas.append((origen, destino, distancia))

    return aristas

def guardar_grafo(aeropuertos, aristas):
    with ARCHIVO_GRAFO.open("w", encoding="utf-8") as archivo:

        archivo.write(f"{len(aeropuertos)}\n")

        for identificador in sorted(aeropuertos):
            latitud, longitud, codigo_iata = aeropuertos[identificador]

            archivo.write(
                f"{identificador} {latitud} {longitud} {codigo_iata}\n"
            )

        archivo.write(f"{len(aristas)}\n")

        for origen, destino, distancia in aristas:
            archivo.write(
                f"{origen} {destino} {distancia:.3f}\n"
            )

def main():
    print("Cargando aeropuertos...")
    aeropuertos = cargar_aeropuertos()

    print("Cargando rutas...")
    aristas = cargar_rutas(aeropuertos)

    print("Guardando grafo...")
    guardar_grafo(aeropuertos, aristas)

    print("\nPreprocesamiento completado.")
    print(f"Aeropuertos: {len(aeropuertos)}")
    print(f"Conexiones: {len(aristas)}")
    print(f"Archivo generado: {ARCHIVO_GRAFO}")


if __name__ == "__main__":
    main()
