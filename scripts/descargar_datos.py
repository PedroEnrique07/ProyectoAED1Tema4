
from pathlib import Path
import requests

ROOT = Path(__file__).resolve().parent.parent
DATA = ROOT / "data"

URL_AEROPUERTOS = "https://raw.githubusercontent.com/jpatokal/openflights/master/data/airports.dat"
URL_RUTAS = "https://raw.githubusercontent.com/jpatokal/openflights/master/data/routes.dat"

def descargar(url, destino):
    print(f"Descargando {destino.name}...")

    respuesta = requests.get(url, timeout=60)
    respuesta.raise_for_status()

    destino.write_bytes(respuesta.content)

    print(f"Guardado en {destino}")

def main():
    DATA.mkdir(parents=True, exist_ok=True)

    descargar(URL_AEROPUERTOS, DATA / "airports.dat")
    descargar(URL_RUTAS, DATA / "routes.dat")

    print("\nDescarga completada.")


if __name__ == "__main__":
    main()
