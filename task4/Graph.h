#pragma once
#include <vector>
#include <list>
#include <unordered_map>
#include <string>
#include <stdexcept>

class Graph {
public:
    using Vertex = int;
    using AdjList = std::list<Vertex>;
    using AdjMatrix = std::vector<AdjList>; 

    explicit Graph(int vertexCount = 0);

    
    void LoadFromFile(const std::wstring& path);

    std::vector<std::vector<Vertex>> BfsLayers(Vertex startVertex) const;

    void SaveLayersToFile(const std::wstring& path,
        const std::vector<std::vector<Vertex>>& layers) const;

    int  VertexCount() const noexcept { return static_cast<int>(adjacency_.size()); }
    const AdjMatrix& Adjacency() const noexcept { return adjacency_; }

private:
    AdjMatrix adjacency_;

    void ValidateVertex(Vertex v) const;
};