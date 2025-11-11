#pragma once
#include <vector>
#include <string>
#include <map>
#include <fstream>
#include <sstream>
#include <memory>
#include <utility> // Para std::pair

class Graph {
private:
    std::vector<std::string> nodes;
    std::vector<std::vector<int>> matrix;
    std::map<int, std::pair<int, int>> nodePositions;
    int size;

    // Métodos de persistencia
    void guardarReporte(const std::string& accion, const std::string& detalles);
    bool cargandoDesdeArchivo;

public:
    Graph();

    // Operaciones básicas
    void addNode(std::string name);
    void addNodeWithPosition(std::string name, int x, int y);
    void addEdge(int i, int j, int weight);
    void removeEdge(int i, int j);

    // Búsquedas y algoritmos
    int findNodeIndex(std::string name);
    void dijkstraPath(int start, int end, std::vector<int>& path);
    void bfs(int start, std::vector<int>& order);
    void dfs(int start, std::vector<int>& order);
    void primMST(std::vector<std::pair<int, int>>& mst);
    void kruskalMST(std::vector<std::pair<int, int>>& mst);

    // Métodos de información
    int getSize();
    std::vector<std::string> getNodes();
    std::vector<std::vector<int>> getMatrix();
    std::map<int, std::pair<int, int>> getNodePositions();
    void setNodePosition(int index, int x, int y);
    std::pair<int, int> getNodePosition(int index);

    // Sistema de persistencia
    bool guardarEnArchivo(const std::string& archivo);
    bool cargarDesdeArchivo(const std::string& archivo);
    void guardarBusqueda(const std::string& tipo, const std::vector<int>& camino, int peso = -1);
    void limpiarArchivo(const std::string& archivo);

    // Métodos de análisis
    int contarAristas();
    bool esConexo();
    int gradoNodo(int index);
    std::vector<int> obtenerVecinos(int index);

    // NUEVO: Método de utilidad para mostrar información
    void mostrarInformacion();
};