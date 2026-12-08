#include "GraphStructures.h"

void Graph::clear() {
    m_vertices.clear();
    m_edges.clear();
    m_vertexCount = 0;
}

bool Graph::addVertex(float x, float y) {
    m_vertices.push_back({m_vertexCount, x, y});
    m_vertexCount++;
    return true;
}

bool Graph::removeVertex(int id) {
    if (id < 0 || id >= m_vertexCount) return false;
    m_vertices.erase(std::remove_if(m_vertices.begin(), m_vertices.end(), [id](const RenderVertex& v){ return v.id == id; }), m_vertices.end());
    m_edges.erase(std::remove_if(m_edges.begin(), m_edges.end(), [id](const Edge& e){ return e.u == id || e.v == id; }), m_edges.end());
    return true;
}

bool Graph::addEdge(int u, int v, int weight) {
    if (u < 0 || u >= m_vertexCount || v < 0 || v >= m_vertexCount || u == v) return false;
    if (hasEdge(u, v)) return false; // Prevent duplicates
    
    m_edges.push_back({u, v, m_weighted ? weight : 1});
    if (!m_directed) m_edges.push_back({v, u, m_weighted ? weight : 1});
    return true;
}

bool Graph::removeEdge(int u, int v) {
    auto oldSize = m_edges.size();
    m_edges.erase(std::remove_if(m_edges.begin(), m_edges.end(), [u, v](const Edge& e){ return e.u == u && e.v == v; }), m_edges.end());
    if (!m_directed) {
        m_edges.erase(std::remove_if(m_edges.begin(), m_edges.end(), [u, v](const Edge& e){ return e.u == v && e.v == u; }), m_edges.end());
    }
    return m_edges.size() < oldSize;
}

bool Graph::hasEdge(int u, int v) const {
    for (const auto& e : m_edges) if (e.u == u && e.v == v) return true;
    return false;
}

int Graph::getEdgeWeight(int u, int v) const {
    for (const auto& e : m_edges) if (e.u == u && e.v == v) return e.weight;
    return 1;
}

void Graph::moveVertex(int id, float x, float y) {
    for (auto& v : m_vertices) if (v.id == id) { v.x = x; v.y = y; break; }
}

int Graph::getVertexAt(float x, float y, float radius) const {
    for (const auto& v : m_vertices) {
        float dx = v.x - x, dy = v.y - y;
        if (dx*dx + dy*dy <= radius*radius) return v.id;
    }
    return -1;
}

std::vector<std::vector<std::pair<int, int>>> Graph::getAdjList() const {
    std::vector<std::vector<std::pair<int, int>>> adj(m_vertexCount);
    for (const auto& e : m_edges) {
        adj[e.u].push_back({e.v, e.weight});
    }
    return adj;
}