#include "pch.h"
#include "Graph.h"

#include <fstream>
#include <sstream>
#include <queue>
#include <vector>
#include <algorithm>

Graph::Graph(int vertexCount)
    : adjacency_(vertexCount)
{
    if (vertexCount < 0)
        throw std::invalid_argument("Vertex count cannot be negative");
}

void Graph::LoadFromFile(const std::wstring& path)
{
    std::wifstream file(path);
    if (!file.is_open())
        throw std::runtime_error("Cannot open file for reading");

    int n = 0;
    if (!(file >> n) || n <= 0)
        throw std::runtime_error("Invalid vertex count in file");

    adjacency_.assign(n, AdjList{});

    std::wstring line;
    std::getline(file, line); 

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::wistringstream ss(line);
        Vertex v = 0;
        if (!(ss >> v))
            throw std::runtime_error("Invalid vertex number in file");

        ValidateVertex(v);

        Vertex u = 0;
        while (ss >> u) {
            ValidateVertex(u);
            adjacency_[v].push_back(u);
        }
    }
}

std::vector<std::vector<Graph::Vertex>>
Graph::BfsLayers(Vertex startVertex) const
{
    ValidateVertex(startVertex);

    const int n = VertexCount();
    std::vector<int>  layerOf(n, -1);   
    std::vector<std::vector<Vertex>> layers;

    layerOf[startVertex] = 0;
    layers.push_back({ startVertex });

    std::queue<Vertex> current;
    current.push(startVertex);

    while (!current.empty()) {
        std::vector<Vertex> nextLayer;
        std::queue<Vertex>  next;

        while (!current.empty()) {
            Vertex v = current.front();
            current.pop();

            for (Vertex u : adjacency_[v]) {
                if (layerOf[u] == -1) {
                    layerOf[u] = layerOf[v] + 1;
                    nextLayer.push_back(u);
                    next.push(u);
                }
            }
        }

        if (!nextLayer.empty())
            layers.push_back(std::move(nextLayer));

        current = std::move(next);
    }

    return layers;
}

void Graph::SaveLayersToFile(const std::wstring& path,
    const std::vector<std::vector<Vertex>>& layers) const
{
    std::wofstream file(path);
    if (!file.is_open())
        throw std::runtime_error("Cannot open file for writing");

    for (int i = 0; i < static_cast<int>(layers.size()); ++i) {
        file << L"Layer " << i << L": ";
        for (Vertex v : layers[i])
            file << v << L" ";
        file << L"\n";
    }
}

void Graph::ValidateVertex(Vertex v) const
{
    if (v < 0 || v >= VertexCount())
        throw std::out_of_range("Vertex index out of range: " + std::to_string(v));
}