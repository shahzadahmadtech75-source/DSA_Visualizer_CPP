#pragma once
#include "Screen.h"
#include "GraphStructures.h"
#include "UITheme.h"
#include <vector>
#include <string>
#include <map>
#include <set>

class App;

class GraphScreen : public Screen {
public:
    GraphScreen(App* app, const AssetManager* assets);
    ~GraphScreen() override;

    void onEnter() override;
    void update(float dt, sf::Vector2f mouse) override;
    void onResize(sf::Vector2u size) override;
    void draw(sf::RenderTarget& target) const override;
    bool handleEvent(const sf::Event& event, sf::Vector2f mouse) override;

private:
    void layout();
    void drawHeader(sf::RenderTarget& target) const;
    void drawControls(sf::RenderTarget& target) const;
    void drawGraph(sf::RenderTarget& target) const;
    void drawInfoPanel(sf::RenderTarget& target) const;

    // Animation & Algorithms
    void generateBFS(int src);
    void generateDFS(int src);
    void generateDijkstra(int src, int dst);
    void generatePrim(int src);
    void generateKruskal();
    
    void updateStepVisuals();
    void resetAlgoState();

    App* m_app = nullptr;
    Graph m_graph;
    mutable sf::FloatRect m_canvasRect{};

    // UI State
    int m_selAlgo = 0; // 0=BFS, 1=DFS, 2=Dijkstra, 3=Prim, 4=Kruskal
    std::string m_inputStrU, m_inputStrV, m_inputStrW;
    bool m_isTypingU = false, m_isTypingV = false, m_isTypingW = false;
    std::string m_message;
    sf::Color m_msgColor = Theme::TextSecondary;
    
    // Dragging
    int m_dragNodeId = -1;
    sf::Vector2f m_dragOffset;

    // Algorithm Playback
    bool m_isPlaying = false;
    int m_stepIndex = 0;
    float m_animTime = 0.f;
    float m_speed = 0.5f; // seconds per step
    
    // Algorithm Data
    std::vector<int> m_traversalOrder;
    std::vector<int> m_visited;
    std::vector<Edge> m_finalMST;
    std::vector<Edge> m_activeEdges;
    std::vector<int> m_activePath;
    int m_currentVertex = -1;
    int m_srcVertex = -1;
    int m_dstVertex = -1;
    std::string m_statusStr;

    // UI Rects
    sf::FloatRect m_backBtn{};
    sf::FloatRect m_algoRects[5]{};
    sf::FloatRect m_addNodeBtn{}, m_delNodeBtn{}, m_addEdgeBtn{}, m_delEdgeBtn{};
    sf::FloatRect m_randomBtn{}, m_clearBtn{}, m_directedBtn{}, m_weightedBtn{};
    sf::FloatRect m_playBtn{}, m_stepBtn{}, m_resetBtn{};
    sf::FloatRect m_uInputRect{}, m_vInputRect{}, m_wInputRect{};
};