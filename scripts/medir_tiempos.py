import subprocess
import re
import statistics

categorias = {
    "Vuelos directos intercontinentales": [
        ("MAD", "JFK"),
        ("LHR", "JFK"),
        ("SIN", "LHR")
    ],

    "Rutas de largo recorrido con escalas": [
        ("MAD", "SYD"),
        ("MAD", "HND"),
        ("LHR", "AKL")
    ],

    "Conexiones regionales cortas": [
        ("MAD", "BCN"),
        ("MAD", "PMI"),
        ("SIN", "KUL")
    ]
}

for categoria, parejas in categorias.items():
    print(f"\n{categoria}")

    for origen, destino in parejas:
        tiempos = []

        for i in range(10):
            resultado = subprocess.run(
                ["./rutas"],
                input=f"{origen}\n{destino}\n",
                capture_output=True,
                text=True
            )

            coincidencia = re.search(
                r"Tiempo de ejecucion de Dijkstra: ([\d.]+) ms",
                resultado.stdout
            )

            if coincidencia:
                tiempos.append(float(coincidencia.group(1)))

        print(f"\n{origen} -> {destino}")
        print(f"Ejecuciones válidas: {len(tiempos)}")

        if tiempos:
            print(f"Media: {statistics.mean(tiempos):.6f} ms")
            print(f"Mínimo: {min(tiempos):.6f} ms")
            print(f"Máximo: {max(tiempos):.6f} ms")
            print(f"Desviación típica: {statistics.pstdev(tiempos):.6f} ms")
        else:
            print("No se pudieron obtener mediciones.")