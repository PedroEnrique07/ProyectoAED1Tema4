
import subprocess
import re
import statistics

parejas = [
    ("MAD", "HND"),
    ("LHR", "JFK"),
    ("MAD", "SYD"),
    ("SIN", "LHR")
]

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
