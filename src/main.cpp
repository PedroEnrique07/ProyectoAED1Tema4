#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <string>
#include <limits>
#include <queue>
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <functional>
#include <utility>
#include <chrono>
#include <iomanip>
#include <cstdlib>

using namespace std;

struct Aeropuerto {
    int id;
    double latitud;
    double longitud;
    string codigo;
};

struct Arista {
    int destino;
    double distancia;
};

class Grafo {
private:
    vector<Aeropuerto> aeropuertos;
    vector<vector<Arista>> adyacencia;
    unordered_map<int, int> posiciones;

public:

    void cargar(const string& nombreArchivo) {
        ifstream archivo(nombreArchivo);

        if (!archivo) {
            throw runtime_error("No se pudo abrir el archivo del grafo");
        }

        int numAeropuertos;
        archivo >> numAeropuertos;

        aeropuertos.resize(numAeropuertos);
        adyacencia.resize(numAeropuertos);

        for (int i = 0; i < numAeropuertos; i++) {
            Aeropuerto aeropuerto;

            archivo >> aeropuerto.id
                    >> aeropuerto.latitud
                    >> aeropuerto.longitud
                    >> aeropuerto.codigo;

            aeropuertos[i] = aeropuerto;
            posiciones[aeropuerto.id] = i;
        }

        int numAristas;
        archivo >> numAristas;

        for (int i = 0; i < numAristas; i++) {
            int origen, destino;
            double distancia;

            archivo >> origen >> destino >> distancia;

            int posOrigen = posiciones.at(origen);
            int posDestino = posiciones.at(destino);

            adyacencia[posOrigen].push_back(
                {posDestino, distancia}
            );
        }
    }

    int buscarAeropuerto(const string& codigo) const {
        for (int i = 0; i < (int)aeropuertos.size(); i++) {
            if (aeropuertos[i].codigo == codigo) {
                return i;
            }
        }

        return -1;
    }

    const Aeropuerto& obtenerAeropuerto(int posicion) const {
        return aeropuertos[posicion];
    }

    

    vector<int> dijkstra(int origen, int destino) const {
        const double INF = numeric_limits<double>::infinity();

        int n = (int)aeropuertos.size();

        vector<double> distancias(n, INF);
        vector<int> anterior(n, -1);

        auto inicio = chrono::high_resolution_clock::now();

        priority_queue<
            pair<double, int>,
            vector<pair<double, int>>,
            greater<pair<double, int>>
        > cola;

        distancias[origen] = 0;
        cola.push({0, origen});

        while (!cola.empty()) {
            double distanciaActual = cola.top().first;
            int actual = cola.top().second;
            cola.pop();

            if (distanciaActual > distancias[actual]) {
                continue;
            }

            if (actual == destino) {
                break;
            }

            for (const Arista& arista : adyacencia[actual]) {
                int vecino = arista.destino;
                double nuevaDistancia = distanciaActual + arista.distancia;

                if (nuevaDistancia < distancias[vecino]) {
                    distancias[vecino] = nuevaDistancia;
                    anterior[vecino] = actual;

                    cola.push({nuevaDistancia, vecino});
                }
            }
        }

        auto fin = chrono::high_resolution_clock::now();

        chrono::duration<double, milli> tiempo = fin - inicio;

        cout << "Tiempo de ejecucion de Dijkstra: "
            << tiempo.count() << " ms\n";

        if (distancias[destino] == INF) {
            cout << "No existe una ruta entre estos aeropuertos.\n";
            return {};
        }

        vector<int> ruta;

        for (int actual = destino; actual != -1; actual = anterior[actual]) {
            ruta.push_back(actual);
        }

        reverse(ruta.begin(), ruta.end());

        cout << "\nRuta de menor distancia:\n";

        for (int i = 0; i < (int)ruta.size(); i++) {
            cout << aeropuertos[ruta[i]].codigo;

            if (i < (int)ruta.size() - 1) {
                cout << " -> ";
            }
        }
        cout << "\nDistancia total: "
             << distancias[destino] << " km\n";
        return ruta;
    }

    
    void escribirMapa(const vector<int>& ruta, const string& fichero) const {
        ofstream html(fichero);

        if (!html) {
            throw runtime_error("No se puede escribir " + fichero);
        }

        html << setprecision(8)
            << "<!doctype html>\n<html lang='es'>\n<head>\n<meta charset='utf-8'>\n"
            << "<title>Ruta de menor distancia</title>\n"
            << "<link rel='stylesheet' href='https://unpkg.com/leaflet@1.9.4/dist/leaflet.css'>\n"
            << "<script src='https://unpkg.com/leaflet@1.9.4/dist/leaflet.js'></script>\n"
            << "<style>html, body, #mapa { height: 100%; margin: 0; }</style>\n"
            << "</head>\n<body>\n<div id='mapa'></div>\n<script>\n"
            << "const ruta = [\n";

        for (int v : ruta) {
            html << "  [" << aeropuertos[v].latitud
                 << ", " << aeropuertos[v].longitud << "],\n";
        }

        html << "];\n"
            << "const mapa = L.map('mapa');\n"
            << "L.tileLayer('https://server.arcgisonline.com/ArcGIS/rest/services/"
            << "World_Street_Map/MapServer/tile/{z}/{y}/{x}', {\n"
            << "  maxZoom: 19, attribution: 'Tiles &copy; Esri'\n"
            << "}).addTo(mapa);\n"
            << "const linea = L.polyline(ruta, { color: 'red', weight: 5 }).addTo(mapa);\n"
            << "const codigos = [\n";

        for (int v : ruta) {
            html << "  '" << aeropuertos[v].codigo << "',\n";
        }

        html << "];\n"
            << "ruta.forEach((punto, i) => {\n"
            << "  L.circleMarker(punto, {\n"
            << "    radius: 6,\n"
            << "    color: 'blue',\n"
            << "    fillColor: 'white',\n"
            << "    fillOpacity: 1,\n"
            << "    weight: 2\n"
            << "}).addTo(mapa).bindPopup(\n"
            << "  i === 0 ? 'Origen:<br>' + codigos[i] :\n"
            << "  i === ruta.length - 1 ? 'Destino:<br>' + codigos[i] :\n"
            << "  codigos[i]\n"
            << ");\n"
            << "});\n"
            << "mapa.fitBounds(linea.getBounds(), { padding: [30, 30] });\n"
            << "</script>\n</body>\n</html>\n";
    }

};

int main(int argc, char* argv[]) {
    bool mostrarMapa = false;
    if (argc == 2 && string(argv[1]) == "--mapa") {
        mostrarMapa = true;
    }

    try {
        Grafo grafo;

        grafo.cargar("data/airports.graph");

        string origen, destino;

        cout << "Introduce el codigo IATA del aeropuerto de origen: ";
        cin >> origen;

        cout << "Introduce el codigo IATA del aeropuerto de destino: ";
        cin >> destino;

        int posOrigen = grafo.buscarAeropuerto(origen);
        int posDestino = grafo.buscarAeropuerto(destino);

        if (posOrigen == -1) {
            cout << "El aeropuerto de origen no existe.\n";
            return 1;
        }

        if (posDestino == -1) {
            cout << "El aeropuerto de destino no existe.\n";
            return 1;
        }

        vector<int> ruta = grafo.dijkstra(posOrigen, posDestino);

        if (mostrarMapa && !ruta.empty()) {
            const string ficheroMapa = "ruta.html";
            grafo.escribirMapa(ruta, ficheroMapa);
            cout << "Mapa guardado en " << ficheroMapa << '\n';
            #if defined(__APPLE__)
                const string abrir = "open ";
            #else
                const string abrir =
                    getenv("WSL_DISTRO_NAME") ? "explorer.exe " : "xdg-open ";
            #endif

                if (system((abrir + ficheroMapa + " >/dev/null 2>&1 &").c_str()) != 0) {
                    cout << "Abre el mapa manualmente en el navegador.\n";
                }
        }

    } catch (const exception& e) {
        cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}