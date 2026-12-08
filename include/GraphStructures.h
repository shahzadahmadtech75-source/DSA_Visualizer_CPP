#pragma once
#include <vector>
#include <string>
#include <map>
#include <queue>
#include <algorithm>

struct Edge {
    int u, v;
    int weight;
    bool operator<(const Edge& other) const { return weight < other.weight; }
};

struct RenderVertex {
    int id;
    float x, y;
};

class Graph {
public:
    Graph() = default;
    ~Graph() = default;

    void clear();
    bool addVertex(float x, float y);
    bool removeVertex(int id);
    bool addEdge(int u, int v, int weight);
    bool removeEdge(int u, int v);
    
    void setDirected(bool d) { m_directed = d; }
    void setWeighted(bool w) { m_weighted = w; }
    bool isDirected() const { return m_directed; }
    bool isWeighted() const { return m_weighted; }

    int vertexCount() const { return m_vertexCount; }
    int edgeCount() const { return static_cast<int>(m_edges.size()); }
    
    // Graph queries
    const std::vector<Edge>& edges() const { return m_edges; }
    const std::vector<RenderVertex>& vertices() const { return m_vertices; }
    bool hasEdge(int u, int v) const;
    int getEdgeWeight(int u, int v) const;
    
    // Adjacency list generation
    std::vector<std::vector<std::pair<int, int>>> getAdjList() const;

    // Dragging
    void moveVertex(int id, float x, float y);
    int getVertexAt(float x, float y, float radius) const;

private:
    std::vector<RenderVertex> m_vertices;
    std::vector<Edge> m_edges;
    int m_vertexCount = 0;
    bool m_directed = false;
    bool m_weighted = true;
};

class DisjointSet {
public:
    explicit DisjointSet(int n) { for (int i = 0; i < n; ++i) parent.push_back(i), rank.push_back(0); }
    int find(int i) {
        if (parent[i] == i) return i;
        return parent[i] = find(parent[i]);
    }
    void unite(int i, int j) {
        int rootI = find(i), rootJ = find(j);
        if (rootI != rootJ) {
            if (rank[rootI] < rank[rootJ]) std::swap(rootI, rootJ);
            parent[rootJ] = rootI;
            if (rank[rootI] == rank[rootJ]) rank[rootI]++;
        }
    }
private:
    std::vector<int> parent, rank;
};