#include "GraphScreen.h"
#include "App.h"
#include "UITheme.h"
#include <sstream>
#include <cmath>
#include "SettingsManager.h"
#include <algorithm>

GraphScreen::GraphScreen(App* app, const AssetManager* assets) : m_app(app) {
    m_assets = assets;
}

GraphScreen::~GraphScreen() = default;

void GraphScreen::onEnter() { layout(); }

void GraphScreen::onResize(sf::Vector2u size) {
    m_viewport = size;
    layout();
}

void GraphScreen::layout() {
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 24.f;
    const float top = Theme::HeaderHeight + 84.f;
    const float W = static_cast<float>(m_viewport.x);
    const float H = static_cast<float>(m_viewport.y);

    m_backBtn = {{side + pad, 20.f}, {96.f, 32.f}};

    // Graph Canvas
    m_canvasRect = {{side + pad, top + 80.f}, {W - side - pad * 2.f - 260.f, H - top - pad - 80.f}};

    // Algorithm Selectors
    float x = side + pad;
    for (int i = 0; i < 5; ++i) {
        m_algoRects[i] = {{x, top + 8.f}, {85.f, 26.f}};
        x += 90.f;
    }

    // Controls row 2
    float y2 = top + 44.f;
    m_addNodeBtn = {{side + pad, y2}, {90.f, 26.f}};
    m_delNodeBtn = {{side + pad + 100.f, y2}, {90.f, 26.f}};
    m_addEdgeBtn = {{side + pad + 200.f, y2}, {90.f, 26.f}};
    m_delEdgeBtn = {{side + pad + 300.f, y2}, {90.f, 26.f}};
    m_randomBtn  = {{side + pad + 400.f, y2}, {100.f, 26.f}};
    m_clearBtn   = {{side + pad + 510.f, y2}, {70.f, 26.f}};
    
    m_uInputRect = {{side + pad + 590.f, y2}, {40.f, 26.f}};
    m_vInputRect = {{side + pad + 635.f, y2}, {40.f, 26.f}};
    m_wInputRect = {{side + pad + 680.f, y2}, {40.f, 26.f}};

    // Controls row 3
    float y3 = y2 + 36.f;
    m_playBtn  = {{side + pad, y3}, {80.f, 26.f}};
    m_stepBtn  = {{side + pad + 90.f, y3}, {80.f, 26.f}};
    m_resetBtn = {{side + pad + 180.f, y3}, {80.f, 26.f}};
    m_directedBtn = {{side + pad + 280.f, y3}, {120.f, 26.f}};
    m_weightedBtn = {{side + pad + 410.f, y3}, {120.f, 26.f}};
}

void GraphScreen::resetAlgoState() {
    m_isPlaying = false;
    m_stepIndex = 0;
    m_traversalOrder.clear();
    m_visited.clear();
    m_finalMST.clear();
    m_activeEdges.clear();
    m_activePath.clear();
    m_currentVertex = -1;
    m_statusStr = "";
    m_animTime = 0.f;
}

void GraphScreen::generateBFS(int src) {
    resetAlgoState();
    if (src < 0 || src >= m_graph.vertexCount()) return;   
    m_srcVertex = src;
    auto adj = m_graph.getAdjList();
    std::vector<bool> visited(m_graph.vertexCount(), false);
    std::queue<int> q;
    q.push(src);
    visited[src] = true;
    
    m_statusStr = "BFS: Queue = [" + std::to_string(src) + "]";
    
    while (!q.empty()) {
        int curr = q.front(); q.pop();
        m_traversalOrder.push_back(curr);
        
        for (auto& pair : adj[curr]) {
            int neighbor = pair.first;
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                q.push(neighbor);
                m_activeEdges.push_back({curr, neighbor, 0});
            }
        }
    }
}

void GraphScreen::generateDFS(int src) {
    resetAlgoState();
    if (src < 0 || src >= m_graph.vertexCount()) return; 
    m_srcVertex = src;
    auto adj = m_graph.getAdjList();
    std::vector<bool> visited(m_graph.vertexCount(), false);
    
    std::function<void(int)> dfs = [&](int u) {
        visited[u] = true;
        m_traversalOrder.push_back(u);
        for (auto& pair : adj[u]) {
            int v = pair.first;
            if (!visited[v]) {
                m_activeEdges.push_back({u, v, 0});
                dfs(v);
            }
        }
    };
    m_statusStr = "DFS: Starting at " + std::to_string(src);
    dfs(src);
}

void GraphScreen::generateDijkstra(int src, int dst) {
    resetAlgoState();
    if (src < 0 || src >= m_graph.vertexCount()) return;   // <-- ADD THIS
    if (dst < 0 || dst >= m_graph.vertexCount()) return;  
    m_srcVertex = src;
    m_dstVertex = dst;
    auto adj = m_graph.getAdjList();
    int n = m_graph.vertexCount();
    
    std::vector<int> dist(n, 999999);
    std::vector<int> parent(n, -1);
    dist[src] = 0;
    
    // Check for negative weights
    for (const auto& e : m_graph.edges()) {
        if (e.weight < 0) {
            m_msgColor = sf::Color(255, 120, 90);
            m_statusStr = "Error: Negative weights not allowed.";
            return;
        }
    }

    using pii = std::pair<int, int>;
    std::priority_queue<pii, std::vector<pii>, std::greater<pii>> pq;
    pq.push({0, src});
    
    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();
        
        if (d > dist[u]) continue;
        m_traversalOrder.push_back(u);
        
        for (auto& pair : adj[u]) {
            int v = pair.first;
            int w = pair.second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
                m_activeEdges.push_back({u, v, w});
            }
        }
    }
    
    if (dist[dst] == 999999) {
        m_statusStr = "No path exists.";
    } else {
        m_statusStr = "Shortest path cost: " + std::to_string(dist[dst]);
        int curr = dst;
        while (curr != -1) {
            m_activePath.push_back(curr);
            curr = parent[curr];
        }
        std::reverse(m_activePath.begin(), m_activePath.end());
    }
}

void GraphScreen::generatePrim(int src) {
    resetAlgoState();
    if (src < 0 || src >= m_graph.vertexCount()) return;   // <-- ADD THIS
    
    if (m_graph.isDirected()) { m_statusStr = "Prim requires undirected graph."; return; }
    
    auto adj = m_graph.getAdjList();
    int n = m_graph.vertexCount();
    std::vector<bool> inMST(n, false);
    
    using pii = std::pair<int, int>;
    std::priority_queue<pii, std::vector<pii>, std::greater<pii>> pq;
    pq.push({0, src});
    
    std::vector<int> key(n, 999999);
    key[src] = 0;

    while (!pq.empty()) {
        int u = pq.top().second;
        pq.pop();
        
        if (inMST[u]) continue;
        inMST[u] = true;
        m_traversalOrder.push_back(u);
        
        for (auto& pair : adj[u]) {
            int v = pair.first;
            int w = pair.second;
            if (!inMST[v] && w < key[v]) {
                key[v] = w;
                m_finalMST.push_back({u, v, w});
                m_activeEdges.push_back({u, v, w});
                pq.push({key[v], v});
            }
        }
    }
    
    int total = 0;
    for (auto& e : m_finalMST) total += e.weight;
    m_statusStr = "MST Weight: " + std::to_string(total);
}

void GraphScreen::generateKruskal() {
    resetAlgoState();
    if (m_graph.vertexCount() == 0) return;  
    if (m_graph.isDirected()) { m_statusStr = "Kruskal requires undirected graph."; return; }
    
    auto edges = m_graph.edges();
    std::sort(edges.begin(), edges.end());
    DisjointSet ds(m_graph.vertexCount());
    
    int total = 0;
    for (const auto& e : edges) {
        if (ds.find(e.u) != ds.find(e.v)) {
            ds.unite(e.u, e.v);
            m_finalMST.push_back(e);
            m_activeEdges.push_back(e);
            total += e.weight;
        }
    }
    
    m_statusStr = "MST Weight: " + std::to_string(total);
}

void GraphScreen::update(float dt, sf::Vector2f mouse) {
    if (!m_isPlaying) return;
    
    m_animTime += dt;
    if (m_animTime >= m_speed) {
        m_animTime = 0.f;
        m_stepIndex++;
        if (m_stepIndex >= static_cast<int>(m_traversalOrder.size())) {
            m_isPlaying = false;
            m_stepIndex = static_cast<int>(m_traversalOrder.size()) - 1;
        } else {
            m_currentVertex = m_traversalOrder[m_stepIndex];
        }
    }
}

bool GraphScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse) {
    // Dragging logic
    if (const auto* mb = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mb->button == sf::Mouse::Button::Left) {
            int hit = m_graph.getVertexAt(mouse.x, mouse.y, 20.f);
            if (hit != -1 && m_canvasRect.contains(mouse)) {
                m_dragNodeId = hit;
                for (const auto& v : m_graph.vertices()) {
                    if (v.id == hit) {
                        m_dragOffset = {v.x - mouse.x, v.y - mouse.y};
                        break;
                    }
                }
                return true;
            }
        }
    }
    if (const auto* mb = event.getIf<sf::Event::MouseButtonReleased>()) {
        if (mb->button == sf::Mouse::Button::Left) m_dragNodeId = -1;
    }
    if (m_dragNodeId != -1) {
        m_graph.moveVertex(m_dragNodeId, mouse.x + m_dragOffset.x, mouse.y + m_dragOffset.y);
        return true;
    }

    // Typing inputs
    if (m_isTypingU || m_isTypingV || m_isTypingW) {
        if (const auto* t = event.getIf<sf::Event::TextEntered>()) {
            if (t->unicode == 8) {
                if (m_isTypingU && !m_inputStrU.empty()) m_inputStrU.pop_back();
                if (m_isTypingV && !m_inputStrV.empty()) m_inputStrV.pop_back();
                if (m_isTypingW && !m_inputStrW.empty()) m_inputStrW.pop_back();
            } else if (t->unicode >= '0' && t->unicode <= '9') {
                if (m_isTypingU && m_inputStrU.length() < 3) m_inputStrU += (char)t->unicode;
                if (m_isTypingV && m_inputStrV.length() < 3) m_inputStrV += (char)t->unicode;
                if (m_isTypingW && m_inputStrW.length() < 3) m_inputStrW += (char)t->unicode;
            }
            return true;
        }
        if (const auto* kp = event.getIf<sf::Event::KeyPressed>()) {
            if (kp->code == sf::Keyboard::Key::Enter) { m_isTypingU = m_isTypingV = m_isTypingW = false; return true; }
        }
    }

    if (const auto* mb = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mb->button == sf::Mouse::Button::Left) {
            m_isTypingU = m_uInputRect.contains(mouse);
            m_isTypingV = m_vInputRect.contains(mouse);
            m_isTypingW = m_wInputRect.contains(mouse);
            if (m_isTypingU || m_isTypingV || m_isTypingW) return true;

            if (m_backBtn.contains(mouse)) { if (m_app) m_app->navigateTo(Section::Home); return true; }

            int u = m_inputStrU.empty() ? -1 : std::stoi(m_inputStrU);
            int v = m_inputStrV.empty() ? -1 : std::stoi(m_inputStrV);
            int w = m_inputStrW.empty() ? 1 : std::stoi(m_inputStrW);

            auto fail = [&](std::string m) { m_message = m; m_msgColor = sf::Color(255, 120, 90); };
            auto success = [&](std::string m) { m_message = m; m_msgColor = sf::Color(120, 220, 160); };

            // Algo Selectors
            for (int i = 0; i < 5; ++i) {
                if (m_algoRects[i].contains(mouse)) { m_selAlgo = i; resetAlgoState(); return true; }
            }

            if (m_addNodeBtn.contains(mouse)) {
                m_graph.addVertex(m_canvasRect.position.x + m_canvasRect.size.x/2 + (rand()%100 - 50), m_canvasRect.position.y + m_canvasRect.size.y/2 + (rand()%100 - 50));
                success("Node added.");
            }
            else if (m_delNodeBtn.contains(mouse)) {
                if (m_graph.removeVertex(u)) success("Node deleted.");
                else fail("Invalid Node ID.");
            }

                        else if (m_randomBtn.contains(mouse)) {
                m_graph.clear();
                resetAlgoState();
                int numNodes = SettingsManager::getInstance().defaultGraphSize;
                
                // 1. Add nodes at random positions inside the canvas
                for (int i = 0; i < numNodes; ++i) {
                    float rx = m_canvasRect.position.x + 50.f + (rand() % static_cast<int>(m_canvasRect.size.x - 100.f));
                    float ry = m_canvasRect.position.y + 50.f + (rand() % static_cast<int>(m_canvasRect.size.y - 100.f));
                    m_graph.addVertex(rx, ry);
                }
                
                // 2. Add random edges (to guarantee connectivity, connect node i to i+1)
                for (int i = 0; i < numNodes - 1; ++i) {
                    int w = 1 + rand() % 15;
                    m_graph.addEdge(i, i + 1, w);
                }
                
                // 3. Add a few extra random edges to make it interesting
                for (int i = 0; i < numNodes; ++i) {
                    if (rand() % 2 == 0) { // 50% chance
                        int u = rand() % numNodes;
                        int v = rand() % numNodes;
                        int w = 1 + rand() % 15;
                        m_graph.addEdge(u, v, w); // addEdge safely rejects duplicates/self-loops
                    }
                }
                
                success("Random graph generated.");
            }
            
            else if (m_addEdgeBtn.contains(mouse)) {
                if (m_graph.addEdge(u, v, w)) success("Edge added.");
                else fail("Invalid edge or duplicate.");
            }
            else if (m_delEdgeBtn.contains(mouse)) {
                if (m_graph.removeEdge(u, v)) success("Edge removed.");
                else fail("Edge not found.");
            }
            else if (m_clearBtn.contains(mouse)) {
                m_graph.clear(); resetAlgoState(); success("Graph cleared.");
            }
            else if (m_directedBtn.contains(mouse)) {
                m_graph.setDirected(!m_graph.isDirected());
            }
            else if (m_weightedBtn.contains(mouse)) {
                m_graph.setWeighted(!m_graph.isWeighted());
            }
            
            // Algo Playback
            else if (m_resetBtn.contains(mouse)) {
                resetAlgoState(); success("Reset.");
            }
                       else if (m_playBtn.contains(mouse) || m_stepBtn.contains(mouse)) {
                if (m_graph.vertexCount() == 0) {
                    fail("Graph is empty. Add nodes first.");
                    return true;
                }

                // Validate source vertex (U input)
                if (u < 0 || u >= m_graph.vertexCount()) {
                    fail("Enter valid Source (U) vertex.");
                    return true;
                }

                // Validate destination for Dijkstra
                if (m_selAlgo == 2 && (v < 0 || v >= m_graph.vertexCount())) {
                    fail("Enter valid Destination (V) vertex.");
                    return true;
                }

                if (m_stepIndex == 0) {
                    // Generate the algorithm script
                    if (m_selAlgo == 0)      generateBFS(u);
                    else if (m_selAlgo == 1) generateDFS(u);
                    else if (m_selAlgo == 2) generateDijkstra(u, v);
                    else if (m_selAlgo == 3) generatePrim(u);
                    else if (m_selAlgo == 4) generateKruskal();

                    if (m_traversalOrder.empty()) {
                        // Some algorithms (Kruskal / Prim) may not fill traversalOrder
                        // but still produced results — allow playback only if
                        // there's something to show.
                        if (m_activeEdges.empty() && m_activePath.empty()) {
                            fail("No valid result for this algorithm.");
                            return true;
                        }
                    } else {
                        m_currentVertex = m_traversalOrder[0];
                    }
                }

                if (m_playBtn.contains(mouse)) m_isPlaying = true;
                else {
                    m_isPlaying = false;
                    m_stepIndex++;
                    if (m_stepIndex < static_cast<int>(m_traversalOrder.size()))
                        m_currentVertex = m_traversalOrder[m_stepIndex];
                    else
                        m_stepIndex = static_cast<int>(m_traversalOrder.size()) - 1;
                }
            }
            
            return true;
        }
    }

    if (const auto* kp = event.getIf<sf::Event::KeyPressed>()) {
        if (kp->code == sf::Keyboard::Key::Escape) { if (m_app) m_app->navigateTo(Section::Home); return true; }
    }
    return false;
}

void GraphScreen::drawHeader(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;

    sf::RectangleShape header({static_cast<float>(m_viewport.x) - side, Theme::HeaderHeight});
    header.setPosition({side, 0.f});
    header.setFillColor(Theme::HeaderBg);
    target.draw(header);

    sf::RectangleShape line({static_cast<float>(m_viewport.x) - side, 1.f});
    line.setPosition({side, Theme::HeaderHeight - 1.f});
    line.setFillColor(Theme::Border);
    target.draw(line);

    sf::Text title(f, "Graph Algorithms", Theme::Section);
    title.setFillColor(Theme::TextPrimary);
    title.setStyle(sf::Text::Bold);
    title.setPosition({side + 28.f, 24.f});
    target.draw(title);

    sf::Text sub(f, "BFS · DFS · Dijkstra · Prim · Kruskal", Theme::Small);
    sub.setFillColor(Theme::TextSecondary);
    sub.setPosition({side + 28.f, 48.f});
    target.draw(sub);
        // Status message on the right side of the header strip
    if (!m_message.empty()) {
        sf::Text msg(f, m_message, Theme::Small);
        msg.setFillColor(m_msgColor);
        auto b = msg.getLocalBounds();
        msg.setPosition({static_cast<float>(m_viewport.x) - 200.f - b.size.x, 50.f});
        target.draw(msg);
    }

    sf::RectangleShape backBg({m_backBtn.size.x, m_backBtn.size.y});
    backBg.setPosition(m_backBtn.position);
    backBg.setFillColor(Theme::CardBg);
    backBg.setOutlineColor(Theme::Border);
    backBg.setOutlineThickness(1.f);
    target.draw(backBg);

    sf::Text backTxt(f, "< Back", Theme::Small);
    backTxt.setFillColor(Theme::TextSecondary);
    auto b = backTxt.getLocalBounds();
    backTxt.setPosition({m_backBtn.position.x + (m_backBtn.size.x - b.size.x)*0.5f - b.position.x, m_backBtn.position.y + (m_backBtn.size.y - b.size.y)*0.5f - b.position.y});
    target.draw(backTxt);
}

void GraphScreen::drawControls(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();

    const char* algos[] = {"BFS", "DFS", "Dijkstra", "Prim", "Kruskal"};
    for (int i = 0; i < 5; ++i) {
        bool active = (m_selAlgo == i);
        auto& r = m_algoRects[i];
        sf::RectangleShape bg({r.size.x, r.size.y});
        bg.setPosition(r.position);
        bg.setFillColor(active ? Theme::AccentSoft : Theme::CardBg);
        bg.setOutlineColor(active ? Theme::Accent : Theme::Border);
        bg.setOutlineThickness(1.f);
        target.draw(bg);
        sf::Text t(f, algos[i], Theme::Small);
        t.setFillColor(active ? Theme::Accent : Theme::TextSecondary);
        auto b = t.getLocalBounds();
        t.setPosition({r.position.x + (r.size.x - b.size.x)*0.5f - b.position.x, r.position.y + (r.size.y - b.size.y)*0.5f - b.position.y});
        target.draw(t);
    }

    auto drawBtn = [&](const sf::FloatRect& r, const std::string& label, bool active = false) {
        sf::RectangleShape bg({r.size.x, r.size.y});
        bg.setPosition(r.position);
        bg.setFillColor(active ? Theme::Accent : Theme::CardBg);
        bg.setOutlineColor(active ? Theme::Accent : Theme::Border);
        bg.setOutlineThickness(1.f);
        target.draw(bg);
        sf::Text t(f, label, Theme::Small);
        t.setFillColor(active ? sf::Color::White : Theme::TextPrimary);
        auto b = t.getLocalBounds();
        t.setPosition({r.position.x + (r.size.x - b.size.x)*0.5f - b.position.x, r.position.y + (r.size.y - b.size.y)*0.5f - b.position.y});
        target.draw(t);
    };

    drawBtn(m_addNodeBtn, "Add Node");
    drawBtn(m_delNodeBtn, "Del Node");
    drawBtn(m_addEdgeBtn, "Add Edge");
    drawBtn(m_delEdgeBtn, "Del Edge");
    drawBtn(m_randomBtn, "Random");
    drawBtn(m_clearBtn, "Clear");
    drawBtn(m_playBtn, m_isPlaying ? "Playing" : "Play", m_isPlaying);
    drawBtn(m_stepBtn, "Step >");
    drawBtn(m_resetBtn, "Reset");
    
    drawBtn(m_directedBtn, m_graph.isDirected() ? "Directed" : "Undirected", m_graph.isDirected());
    drawBtn(m_weightedBtn, m_graph.isWeighted() ? "Weighted" : "Unweighted", m_graph.isWeighted());

    // Inputs
    auto drawInput = [&](const sf::FloatRect& r, const std::string& text, const std::string& placeholder, bool active) {
        sf::RectangleShape bg({r.size.x, r.size.y});
        bg.setPosition(r.position);
        bg.setFillColor(Theme::CardBg);
        bg.setOutlineColor(active ? Theme::Accent : Theme::Border);
        bg.setOutlineThickness(1.f);
        target.draw(bg);
        sf::Text t(f, text.empty() ? placeholder : text + (active ? "|" : ""), Theme::Small);
        t.setFillColor(text.empty() ? Theme::TextMuted : Theme::TextPrimary);
        t.setPosition({r.position.x + 6.f, r.position.y + 4.f});
        target.draw(t);
    };
    drawInput(m_uInputRect, m_inputStrU, "U", m_isTypingU);
    drawInput(m_vInputRect, m_inputStrV, "V", m_isTypingV);
    drawInput(m_wInputRect, m_inputStrW, "W", m_isTypingW);

        sf::Text msg(f, m_message, Theme::Small);
    
}

void GraphScreen::drawGraph(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();

    sf::RectangleShape bg({m_canvasRect.size.x, m_canvasRect.size.y});
    bg.setPosition(m_canvasRect.position);
    bg.setFillColor(Theme::CardBg);
    bg.setOutlineColor(Theme::Border);
    bg.setOutlineThickness(1.f);
    target.draw(bg);
    // Status banner inside the canvas at the top
    
    // Draw Edges
    for (const auto& e : m_graph.edges()) {
        // Skip reverse edge for undirected drawing to prevent double draw
        if (!m_graph.isDirected() && e.u > e.v) continue;

        sf::Vector2f pu, pv;
        for (const auto& v : m_graph.vertices()) {
            if (v.id == e.u) pu = {v.x, v.y};
            if (v.id == e.v) pv = {v.x, v.y};
        }

        sf::Color ec = Theme::BorderStrong;
        for (const auto& me : m_activeEdges) {
            if (me.u == e.u && me.v == e.v) { ec = sf::Color(255, 210, 90); break; }
        }

        sf::VertexArray line(sf::PrimitiveType::Lines, 2);
        line[0].position = pu; line[1].position = pv;
        line[0].color = ec; line[1].color = ec;
        target.draw(line);

        // Arrowhead for directed
        if (m_graph.isDirected()) {
            sf::Vector2f dir = pv - pu;
            float len = std::sqrt(dir.x*dir.x + dir.y*dir.y);
            dir /= len;
            sf::Vector2f perp = {-dir.y, dir.x};
            sf::Vector2f tip = pu + dir * (len - 22.f);
            
            sf::ConvexShape arrow;
            arrow.setPointCount(3);
            arrow.setPoint(0, tip);
            arrow.setPoint(1, tip - dir * 10.f + perp * 5.f);
            arrow.setPoint(2, tip - dir * 10.f - perp * 5.f);
            arrow.setFillColor(ec);
            target.draw(arrow);
        }

        // Weight
        if (m_graph.isWeighted()) {
            sf::Text wt(f, std::to_string(e.weight), 10);
            wt.setFillColor(Theme::TextMuted);
            wt.setPosition({(pu.x + pv.x)*0.5f + 5.f, (pu.y + pv.y)*0.5f - 5.f});
            target.draw(wt);
        }
    }

        // Draw Nodes
    for (const auto& v : m_graph.vertices()) {
        // Default: Dark charcoal with white outline
        sf::Color fill = sf::Color(30, 40, 60); 
        sf::Color textColor = sf::Color::White;
        sf::Color outline = Theme::TextPrimary;

        // Active/Traversal: Bright Yellow with Black text
        if (v.id == m_currentVertex || (v.id == m_srcVertex && m_stepIndex == 0)) {
            fill = sf::Color(255, 210, 90); 
            textColor = sf::Color::Black;
            outline = sf::Color(255, 240, 150);
        }
        
        sf::CircleShape circle(20.f);
        circle.setOrigin({20.f, 20.f});
        circle.setPosition({v.x, v.y});
        circle.setFillColor(fill);
        circle.setOutlineColor(outline);
        circle.setOutlineThickness(2.f);
        target.draw(circle);

        sf::Text valT(f, std::to_string(v.id), Theme::Small);
        valT.setFillColor(textColor);
        // Make the font bold for better readability
        valT.setStyle(sf::Text::Bold); 
        
        auto b = valT.getLocalBounds();
        valT.setPosition({v.x - b.size.x*0.5f - b.position.x, v.y - b.size.y*0.5f - b.position.y - 2.f});
        target.draw(valT);
    }
}

void GraphScreen::drawInfoPanel(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 24.f;
    const float top = Theme::HeaderHeight + 84.f + 80.f;
    const float W = static_cast<float>(m_viewport.x);
    const float H = static_cast<float>(m_viewport.y);

    sf::FloatRect infoRect{{W - pad - 240.f, top}, {240.f, H - top - pad}};
    sf::RectangleShape bg({infoRect.size.x, infoRect.size.y});
    bg.setPosition(infoRect.position);
    bg.setFillColor(Theme::CardBg);
    bg.setOutlineColor(Theme::Border);
    bg.setOutlineThickness(1.f);
    target.draw(bg);

    float x = infoRect.position.x + 16.f;
    float y = infoRect.position.y + 16.f;

    sf::Text h(f, "Graph Info", Theme::Body);
    h.setFillColor(Theme::TextMuted);
    h.setPosition({x, y});
    target.draw(h);
    y += 26.f;

    auto row = [&](const std::string& k, const std::string& v) {
        sf::Text kt(f, k, Theme::Small);
        kt.setFillColor(Theme::TextSecondary);
        kt.setPosition({x, y});
        target.draw(kt);
        sf::Text vt(f, v, Theme::Small);
        vt.setFillColor(Theme::TextPrimary);
        vt.setPosition({x + 100.f, y});
        target.draw(vt);
        y += 18.f;
    };

    row("Vertices:", std::to_string(m_graph.vertexCount()));
    row("Edges:", std::to_string(m_graph.edgeCount()));
    y += 10.f;

    sf::Text status(f, m_statusStr, Theme::Small);
    status.setFillColor(sf::Color(120, 220, 160));
    status.setPosition({x, y});
    target.draw(status);
    y += 24.f;

    if (!m_traversalOrder.empty()) {
        sf::Text travT(f, "Traversal:", Theme::Small);
        travT.setFillColor(Theme::TextMuted);
        travT.setPosition({x, y});
        target.draw(travT);
        y += 18.f;

        std::string seq;
        for (size_t i = 0; i < m_traversalOrder.size(); ++i) {
            seq += std::to_string(m_traversalOrder[i]);
            if (i < m_traversalOrder.size() - 1) seq += " -> ";
        }
        sf::Text seqT(f, seq, Theme::Small);
        seqT.setFillColor(Theme::TextPrimary);
        seqT.setPosition({x, y});
        target.draw(seqT);
        y += 20.f;
    }

    if (!m_finalMST.empty()) {
        sf::Text mstT(f, "MST Edges:", Theme::Small);
        mstT.setFillColor(Theme::TextMuted);
        mstT.setPosition({x, y});
        target.draw(mstT);
        y += 18.f;
        
        for (auto& e : m_finalMST) {
            sf::Text et(f, std::to_string(e.u) + " - " + std::to_string(e.v) + " (w:" + std::to_string(e.weight) + ")", Theme::Small);
            et.setFillColor(Theme::TextPrimary);
            et.setPosition({x + 8.f, y});
            target.draw(et);
            y += 16.f;
        }
    }
}

void GraphScreen::draw(sf::RenderTarget& target) const {
    drawHeader(target);
    drawGraph(target);
    drawInfoPanel(target);
    drawControls(target);   // <-- Moved to the end so text is on top
}