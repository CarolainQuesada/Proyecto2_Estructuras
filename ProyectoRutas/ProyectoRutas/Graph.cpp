#include "Graph.h"
#include <queue>
#include <stack>
#include <algorithm>
#include <climits>
#include <set>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <chrono>

Graph::Graph() {
    size = 0;
    cargandoDesdeArchivo = false;
}

// Operaciones básicas del grafo
void Graph::addNode(std::string name) {
    int indiceActual = size; // El nuevo nodo estará en este índice

    nodes.push_back(name);
    size++;

    // Redimensionar matriz
    for (auto& row : matrix) {
        row.resize(size, 0);
    }
    matrix.resize(size, std::vector<int>(size, 0));

    if (!cargandoDesdeArchivo) {
        guardarReporte("Nodo agregado",
            "Nodo: " + name + ", Índice: " + std::to_string(indiceActual) +
            ", Total nodos: " + std::to_string(size));
        guardarEnArchivo("caminos.txt");
    }
}

void Graph::addNodeWithPosition(std::string name, int x, int y) {
    // Guardar el índice ANTES de agregar el nodo
    int indiceNuevoNodo = size;

    // Usar el índice que guardamos
    nodePositions[indiceNuevoNodo] = std::make_pair(x, y);
    addNode(name);

}

void Graph::addEdge(int i, int j, int weight) {
    if (i >= 0 && i < size && j >= 0 && j < size) {
        matrix[i][j] = weight;
        matrix[j][i] = weight; // Grafo no dirigido

        if (!cargandoDesdeArchivo) {
            guardarReporte("Arista agregada",
                "Arista: " + nodes[i] + " <-> " + nodes[j] + ", Peso: " + std::to_string(weight));
            guardarEnArchivo("caminos.txt"); 
        }
    }
}
void Graph::removeEdge(int i, int j) {
    if (i >= 0 && i < size && j >= 0 && j < size) {
        int pesoAnterior = matrix[i][j];
        matrix[i][j] = 0;
        matrix[j][i] = 0;

        if (!cargandoDesdeArchivo) {
            guardarReporte("Arista eliminada",
                "Arista: " + nodes[i] + " <-> " + nodes[j] + ", Peso anterior: " + std::to_string(pesoAnterior));
            guardarEnArchivo("caminos.txt"); 
        }
    }
}

// Métodos de información
int Graph::getSize() {
    return size;
}

std::vector<std::string> Graph::getNodes() {
    return nodes;
}

std::vector<std::vector<int>> Graph::getMatrix() {
    return matrix;
}

std::map<int, std::pair<int, int>> Graph::getNodePositions() {
    return nodePositions;
}

int Graph::findNodeIndex(std::string name) {
    for (int i = 0; i < nodes.size(); i++) {
        if (nodes[i] == name) return i;
    }
    return -1;
}

void Graph::setNodePosition(int index, int x, int y) {
    if (index >= 0 && index < size) {
        nodePositions[index] = std::make_pair(x, y);
    }
}

std::pair<int, int> Graph::getNodePosition(int index) {
    if (nodePositions.find(index) != nodePositions.end()) {
        return nodePositions[index];
    }
    return std::make_pair(-1, -1);
}

// i. ALGORITMO DE CAMINOS MÁS CORTOS - DIJKSTRA
void Graph::dijkstraPath(int start, int end, std::vector<int>& path) {
    path.clear();
    
    if (start < 0 || start >= size || end < 0 || end >= size) {
        guardarBusqueda("DIJKSTRA", path, -1);
        return;
    }

    int n = size;
    std::vector<int> dist(n, INT_MAX);
    std::vector<int> prev(n, -1);
    std::vector<bool> visited(n, false);

    dist[start] = 0;

    for (int i = 0; i < n; i++) {
        // Encontrar el nodo con la distancia mínima
        int minDist = INT_MAX;
        int u = -1;

        for (int j = 0; j < n; j++) {
            if (!visited[j] && dist[j] < minDist) {
                minDist = dist[j];
                u = j;
            }
        }

        if (u == -1) break;
        visited[u] = true;

        // Si llegamos al nodo destino, podemos terminar anticipadamente
        if (u == end) break;

        // Actualizar distancias de los vecinos
        for (int v = 0; v < n; v++) {
            if (!visited[v] && matrix[u][v] > 0 && dist[u] != INT_MAX) {
                int alt = dist[u] + matrix[u][v];
                if (alt < dist[v]) {
                    dist[v] = alt;
                    prev[v] = u;
                }
            }
        }
    }

    // Reconstruir el camino
    for (int at = end; at != -1; at = prev[at]) {
        path.push_back(at);
    }
    std::reverse(path.begin(), path.end());

    if (path.size() == 1 && path[0] != start) {
        path.clear(); // No hay camino
    }

    // Guardar resultado de la búsqueda
    if (!path.empty()) {
        int pesoTotal = 0;
        for (int i = 0; i < path.size() - 1; i++) {
            pesoTotal += matrix[path[i]][path[i+1]];
        }
        guardarBusqueda("DIJKSTRA", path, pesoTotal);
    } else {
        guardarBusqueda("DIJKSTRA", path, -1);
    }
}

// ii. ALGORITMOS DE RECORRIDO - BFS (Recorrido en Anchura)
void Graph::bfs(int start, std::vector<int>& order) {
    order.clear();
    
    if (start < 0 || start >= size) return;

    std::vector<bool> visited(size, false);
    std::queue<int> q;

    visited[start] = true;
    q.push(start);

    while (!q.empty()) {
        int current = q.front();
        q.pop();
        order.push_back(current);

        for (int i = 0; i < size; i++) {
            if (matrix[current][i] > 0 && !visited[i]) {
                visited[i] = true;
                q.push(i);
            }
        }
    }
    
    guardarBusqueda("BFS", order, -1);
}

// ii. ALGORITMOS DE RECORRIDO - DFS (Recorrido en Profundidad)
void Graph::dfs(int start, std::vector<int>& order) {
    order.clear();
    
    if (start < 0 || start >= size) return;

    std::vector<bool> visited(size, false);
    std::stack<int> s;

    s.push(start);

    while (!s.empty()) {
        int current = s.top();
        s.pop();

        if (!visited[current]) {
            visited[current] = true;
            order.push_back(current);

            // Empujar vecinos en orden inverso para mantener el orden natural
            for (int i = size - 1; i >= 0; i--) {
                if (matrix[current][i] > 0 && !visited[i]) {
                    s.push(i);
                }
            }
        }
    }
    
    guardarBusqueda("DFS", order, -1);
}

// iii. ALGORITMO DE EXPANSIÓN MÍNIMA - PRIM
void Graph::primMST(std::vector<std::pair<int, int>>& mst) {
    mst.clear();
    
    if (size == 0) return;

    std::vector<int> parent(size, -1);
    std::vector<int> key(size, INT_MAX);
    std::vector<bool> inMST(size, false);

    key[0] = 0;

    for (int count = 0; count < size - 1; count++) {
        // Encontrar el vértice con el valor key mínimo
        int minKey = INT_MAX;
        int u = -1;

        for (int v = 0; v < size; v++) {
            if (!inMST[v] && key[v] < minKey) {
                minKey = key[v];
                u = v;
            }
        }

        if (u == -1) break;
        inMST[u] = true;

        // Actualizar los valores key de los vértices adyacentes
        for (int v = 0; v < size; v++) {
            if (matrix[u][v] > 0 && !inMST[v] && matrix[u][v] < key[v]) {
                parent[v] = u;
                key[v] = matrix[u][v];
            }
        }
    }

    // Construir el MST
    int pesoTotal = 0;
    for (int i = 1; i < size; i++) {
        if (parent[i] != -1) {
            mst.push_back(std::make_pair(parent[i], i));
            pesoTotal += matrix[parent[i]][i];
        }
    }
    
    // Guardar resultado del MST
    std::vector<int> mstPath;
    for (const auto& arista : mst) {
        mstPath.push_back(arista.first);
        mstPath.push_back(arista.second);
    }
    guardarBusqueda("PRIM_MST", mstPath, pesoTotal);
}

// iii. ALGORITMO DE EXPANSIÓN MÍNIMA - KRUSKAL
void Graph::kruskalMST(std::vector<std::pair<int, int>>& mst) {
    mst.clear();
    
    if (size == 0) return;

    std::vector<std::pair<int, std::pair<int, int>>> edges;

    // Recolectar todas las aristas
    for (int i = 0; i < size; i++) {
        for (int j = i + 1; j < size; j++) {
            if (matrix[i][j] > 0) {
                edges.push_back(std::make_pair(matrix[i][j], std::make_pair(i, j)));
            }
        }
    }

    // Ordenar aristas por peso
    std::sort(edges.begin(), edges.end());

    // Union-Find
    std::vector<int> parent(size);
    for (int i = 0; i < size; i++) parent[i] = i;

    auto find = [&](int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    };

    auto unite = [&](int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX != rootY) {
            parent[rootX] = rootY;
            return true;
        }
        return false;
    };

    // Construir MST
    int pesoTotal = 0;
    for (auto& edge : edges) {
        int u = edge.second.first;
        int v = edge.second.second;
        int peso = edge.first;

        if (unite(u, v)) {
            mst.push_back(std::make_pair(u, v));
            pesoTotal += peso;
        }
    }
    
    // Guardar resultado del MST
    std::vector<int> mstPath;
    for (const auto& arista : mst) {
        mstPath.push_back(arista.first);
        mstPath.push_back(arista.second);
    }
    guardarBusqueda("KRUSKAL_MST", mstPath, pesoTotal);
}

// SISTEMA DE PERSISTENCIA Y REPORTES
bool Graph::guardarEnArchivo(const std::string& archivo) {
    try {
        std::ofstream file(archivo);
        if (!file.is_open()) {
            return false;
        }

        // Formato simple: solo nodos y aristas, sin metadata compleja
        file << "NODOS:" << size << std::endl;

        // Guardar nodos con posiciones (formato: id|nombre|x|y)
        for (int i = 0; i < size; i++) {
            auto pos = getNodePosition(i);
            file << i << "|" << nodes[i] << "|" << pos.first << "|" << pos.second << std::endl;
        }

        file << "ARISTAS:" << std::endl;
        // Guardar aristas (formato: origen|destino|peso)
        for (int i = 0; i < size; i++) {
            for (int j = i + 1; j < size; j++) {
                if (matrix[i][j] > 0) {
                    file << i << "|" << j << "|" << matrix[i][j] << std::endl;
                }
            }
        }

        file.close();
        return true;
    }
    catch (const std::exception& e) {
        return false;
    }
}

bool Graph::cargarDesdeArchivo(const std::string& archivo) {
    try {
        std::ifstream file(archivo);
        if (!file.is_open()) {
            return false;
        }

        cargandoDesdeArchivo = true;

        // Limpiar grafo actual
        nodes.clear();
        matrix.clear();
        nodePositions.clear();
        size = 0;

        std::string linea;
        bool enSeccionAristas = false;

        while (std::getline(file, linea)) {
            // Saltar líneas vacías
            if (linea.empty()) continue;

            // Detectar sección de aristas
            if (linea == "ARISTAS:") {
                enSeccionAristas = true;
                continue;
            }

            if (!enSeccionAristas) {
                // Procesar nodos (formato: id|nombre|x|y)
                if (linea.find("NODOS:") == 0) {
                    // Leer cantidad de nodos (opcional)
                    continue;
                }

                // Es un nodo
                std::stringstream ss(linea);
                std::string token;
                std::vector<std::string> tokens;

                while (std::getline(ss, token, '|')) {
                    tokens.push_back(token);
                }

                if (tokens.size() >= 4) {
                    int id = std::stoi(tokens[0]);
                    std::string nombre = tokens[1];
                    int x = std::stoi(tokens[2]);
                    int y = std::stoi(tokens[3]);

                    // Asegurar que tenemos espacio para este nodo
                    while (size <= id) {
                        addNode("temp_" + std::to_string(size));
                    }

                    // Actualizar nombre y posición
                    nodes[id] = nombre;
                    setNodePosition(id, x, y);
                }
            }
            else {
                // Procesar aristas (formato: origen|destino|peso)
                std::stringstream ss(linea);
                std::string token;
                std::vector<std::string> tokens;

                while (std::getline(ss, token, '|')) {
                    tokens.push_back(token);
                }

                if (tokens.size() >= 3) {
                    int i = std::stoi(tokens[0]);
                    int j = std::stoi(tokens[1]);
                    int peso = std::stoi(tokens[2]);

                    // Asegurar que los nodos existen
                    while (size <= std::max(i, j)) {
                        addNode("temp_" + std::to_string(size));
                    }

                    addEdge(i, j, peso);
                }
            }
        }

        file.close();
        cargandoDesdeArchivo = false;

        guardarReporte("Carga completa",
            "Grafo cargado desde " + archivo + " con " + std::to_string(size) + " nodos");

        return true;
    }
    catch (const std::exception& e) {
        cargandoDesdeArchivo = false;
        guardarReporte("Error en carga", std::string("Error: ") + e.what());
        return false;
    }
}

void Graph::guardarBusqueda(const std::string& tipo, const std::vector<int>& camino, int peso) {
    try {
        std::ofstream file("reportes.txt", std::ios::app);
        if (!file.is_open()) return;

        // Obtener fecha y hora actual
        auto now = std::chrono::system_clock::now();
        std::time_t time = std::chrono::system_clock::to_time_t(now);

        file << "=== REPORTE DE BÚSQUEDA ===" << std::endl;
        file << "FECHA: " << std::ctime(&time);
        file << "TIPO: " << tipo << std::endl;

        if (!camino.empty()) {
            file << "CAMINO: ";
            for (int i = 0; i < camino.size(); i++) {
                file << nodes[camino[i]];
                if (i < camino.size() - 1) file << " -> ";
            }
            file << std::endl;

            if (peso >= 0) {
                file << "PESO TOTAL: " << peso << std::endl;
            }

            file << "DETALLE (índices): ";
            for (int i = 0; i < camino.size(); i++) {
                file << camino[i];
                if (i < camino.size() - 1) file << ",";
            }
            file << std::endl;

            file << "LONGITUD: " << camino.size() << " nodos" << std::endl;
        }
        else {
            file << "RESULTADO: CAMINO NO ENCONTRADO" << std::endl;
        }

        file << "=============================" << std::endl << std::endl;
        file.close();
    }
    catch (...) {

    }
}

void Graph::guardarReporte(const std::string& accion, const std::string& detalles) {
    if (cargandoDesdeArchivo) return;

    try {
        std::ofstream file("reportes.txt", std::ios::app);
        if (!file.is_open()) return;

        // Obtener fecha y hora actual
        auto now = std::chrono::system_clock::now();
        std::time_t time = std::chrono::system_clock::to_time_t(now);

        file << "=== REPORTE DE OPERACIÓN ===" << std::endl;
        file << "FECHA: " << std::ctime(&time);
        file << "ACCIÓN: " << accion << std::endl;
        file << "DETALLES: " << detalles << std::endl;
        file << "ESTADO ACTUAL: " << size << " nodos, " << contarAristas() << " aristas" << std::endl;
        file << "CONEXO: " << (esConexo() ? "SI" : "NO") << std::endl;
        file << "=============================" << std::endl << std::endl;

        file.close();
    }
    catch (...) {
        
    }
}

// Métodos de análisis del grafo
int Graph::contarAristas() {
    int count = 0;
    for (int i = 0; i < size; i++) {
        for (int j = i + 1; j < size; j++) {
            if (matrix[i][j] > 0) count++;
        }
    }
    return count;
}

bool Graph::esConexo() {
    if (size == 0) return true;

    std::vector<bool> visitado(size, false);
    std::queue<int> q;

    visitado[0] = true;
    q.push(0);
    int visitadosCount = 1;

    while (!q.empty()) {
        int actual = q.front();
        q.pop();

        for (int i = 0; i < size; i++) {
            if (matrix[actual][i] > 0 && !visitado[i]) {
                visitado[i] = true;
                visitadosCount++;
                q.push(i);
            }
        }
    }

    return visitadosCount == size;
}

int Graph::gradoNodo(int index) {
    if (index < 0 || index >= size) return 0;

    int grado = 0;
    for (int i = 0; i < size; i++) {
        if (matrix[index][i] > 0) grado++;
    }
    return grado;
}

std::vector<int> Graph::obtenerVecinos(int index) {
    std::vector<int> vecinos;
    if (index < 0 || index >= size) return vecinos;

    for (int i = 0; i < size; i++) {
        if (matrix[index][i] > 0) {
            vecinos.push_back(i);
        }
    }
    return vecinos;
}

void Graph::limpiarArchivo(const std::string& archivo) {
    std::ofstream file(archivo, std::ios::trunc);
    if (file.is_open()) {
        file.close();
        guardarReporte("Archivo limpiado", "Archivo: " + archivo);
    }
}

// Método de utilidad para mostrar información del grafo
void Graph::mostrarInformacion() {
    std::cout << "=== INFORMACION DEL GRAFO ===" << std::endl;
    std::cout << "Nodos: " << size << std::endl;
    std::cout << "Aristas: " << contarAristas() << std::endl;
    std::cout << "Conexo: " << (esConexo() ? "Si" : "No") << std::endl;

    std::cout << "\nLista de nodos:" << std::endl;
    for (int i = 0; i < size; i++) {
        auto pos = getNodePosition(i);
        std::cout << i << ": " << nodes[i] << " (" << pos.first << ", " << pos.second << ")" << std::endl;
    }

    std::cout << "\nMatriz de adyacencia:" << std::endl;
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            std::cout << std::setw(3) << matrix[i][j] << " ";
        }
        std::cout << std::endl;
    }
}