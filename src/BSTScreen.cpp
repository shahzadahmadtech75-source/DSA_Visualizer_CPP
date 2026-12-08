#include "BSTScreen.h"
#include "App.h"
#include "UITheme.h"
#include <sstream>
#include <cmath>
#include <algorithm>
#include <functional>  // <-- Add this
#include <map> 

BSTScreen::BSTScreen(App* app, const AssetManager* assets)
    : m_app(app) {
    m_assets = assets;
}

BSTScreen::~BSTScreen() = default;

void BSTScreen::onEnter() { layout(); }

void BSTScreen::onResize(sf::Vector2u size) {
    m_viewport = size;
    layout();
}

void BSTScreen::layout() {
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 24.f;
    const float top = Theme::HeaderHeight + 84.f;
    const float W = static_cast<float>(m_viewport.x);

    m_backBtn = {{side + pad, 20.f}, {96.f, 32.f}};

    // Row 1
    float y1 = top - 8.f;
    m_inputRect = {{side + pad, y1}, {80.f, 30.f}};
    float bx = side + pad + 90.f;
    
    m_insBtn    = {{bx, y1}, {80.f, 30.f}};
    m_searchBtn = {{bx + 90.f, y1}, {80.f, 30.f}};
    m_delBtn    = {{bx + 180.f, y1}, {80.f, 30.f}};
    m_clearBtn  = {{bx + 270.f, y1}, {80.f, 30.f}};
    
    m_minBtn    = {{bx + 370.f, y1}, {80.f, 30.f}};
    m_maxBtn    = {{bx + 460.f, y1}, {80.f, 30.f}};

    // Row 2 (Traversals)
    float y2 = top + 34.f;
    m_travSelectorRect = {{side + pad, y2}, {120.f, 30.f}};
    m_travBtn = {{side + pad + 130.f, y2}, {120.f, 30.f}};
}

void BSTScreen::computeLayout() const {
    m_nodePositions.clear();
    m_renderNodes.clear();
    if (!m_tree.root()) return;

    // 1. Calculate the theoretical layout (unscaled)
    std::map<BSTNode*, float> nodeX;
    std::map<BSTNode*, int> nodeDepth;
    float currentX = 0.f;
    float currentY = 0.f;
    const float baseSpacingX = 60.f;
    const float baseSpacingY = 70.f;

    std::function<void(BSTNode*, int)> traverse = [&](BSTNode* n, int depth) {
        if (!n) return;
        traverse(n->left, depth + 1);
        nodeX[n] = currentX;
        nodeDepth[n] = depth;
        currentX += baseSpacingX;
        if (depth > currentY) currentY = depth;
        traverse(n->right, depth + 1);
    };
    traverse(m_tree.root(), 0);

    // Find unscaled bounds
    float minX = 99999.f, maxX = -99999.f;
    for (auto& p : nodeX) {
        if (p.second < minX) minX = p.second;
        if (p.second > maxX) maxX = p.second;
    }
    float treeWidth = maxX - minX;
    float treeHeight = currentY * baseSpacingY;

    // 2. Get available panel space
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 24.f;
    const float top = Theme::HeaderHeight + 84.f + 34.f + 80.f;
    const float W = static_cast<float>(m_viewport.x);
    const float H = static_cast<float>(m_viewport.y);
    sf::FloatRect vizRect{{side + pad, top}, {W - side - pad * 2.f - 260.f, H - top - pad}};

    // 3. Calculate Scale Factor (Zoom out if too big)
    float scaleX = (treeWidth > 0) ? (vizRect.size.x - 80.f) / treeWidth : 1.f;
    float scaleY = (treeHeight > 0) ? (vizRect.size.y - 120.f) / treeHeight : 1.f;
    float scale = std::min({1.f, scaleX, scaleY}); // Never zoom in past 1.0
    
    // Don't shrink too much (keep it readable)
    scale = std::max(scale, 0.3f); 

    // 4. Apply scale to spacing and calculate final positions
    float spacingX = baseSpacingX * scale;
    float spacingY = baseSpacingY * scale;
    
    float offsetX = vizRect.position.x + vizRect.size.x * 0.5f - (treeWidth * scale) * 0.5f;
    float offsetY = vizRect.position.y + 60.f;

    std::function<void(BSTNode*, int)> build = [&](BSTNode* n, int depth) {
        if (!n) return;
        
        RenderBSTNode rn;
        rn.id = (int)(intptr_t)n;
        rn.val = n->val;
        rn.x = offsetX + (nodeX[n] - minX) * scale;
        rn.y = offsetY + depth * spacingY;
        rn.isHighlight = (n->val == m_highlightVal);
        rn.isNew = (n->val == m_newNodeVal);
        rn.isSearchPath = std::find(m_searchPath.begin(), m_searchPath.end(), n->val) != m_searchPath.end();
        
        m_nodePositions[n->val] = {rn.x, rn.y};
        m_renderNodes.push_back(rn);
        
        build(n->left, depth + 1);
        build(n->right, depth + 1);
    };
    build(m_tree.root(), 0);
    
    // Save the scale factor so we can shrink the circles and text too
    m_renderScale = scale;
}
void BSTScreen::update(float dt, sf::Vector2f mouse) {
    (void)mouse;
    if (m_isAnimating) {
        m_animTime += dt;
        if (m_animTime >= m_animDuration) {
            m_isAnimating = false;
            m_newNodeVal = -9999;
        }
    }
}

bool BSTScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse) {
    if (m_isTyping) {
        if (const auto* t = event.getIf<sf::Event::TextEntered>()) {
            if (t->unicode == 8) { if (!m_inputStr.empty()) m_inputStr.pop_back(); }
            else if (t->unicode >= '0' && t->unicode <= '9') {
                if (m_inputStr.length() < 4) m_inputStr += static_cast<char>(t->unicode);
            }
            return true;
        }
        if (const auto* kp = event.getIf<sf::Event::KeyPressed>()) {
            if (kp->code == sf::Keyboard::Key::Enter) { m_isTyping = false; return true; }
        }
    }

    if (const auto* mb = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mb->button == sf::Mouse::Button::Left) {
            m_isTyping = m_inputRect.contains(mouse);
            if (m_isTyping) return true;

            if (m_backBtn.contains(mouse)) {
                if (m_app) m_app->navigateTo(Section::Home);
                return true;
            }

            int val = -9999;
            bool hasVal = false;
            try { if (!m_inputStr.empty()) { val = std::stoi(m_inputStr); hasVal = true; } } catch (...) {}

            auto fail = [&](const std::string& msg) { m_message = msg; m_msgColor = sf::Color(255, 120, 90); };
            auto success = [&](const std::string& msg) { m_message = msg; m_msgColor = sf::Color(120, 220, 160); };

            if (m_insBtn.contains(mouse)) {
                if (!hasVal) return fail("Enter value."), true;
                if (m_tree.insert(val)) {
                    success("Inserted " + std::to_string(val));
                    m_newNodeVal = val;
                    m_isAnimating = true; m_animTime = 0.f;
                    m_searchPath.clear();
                } else fail("Duplicate or invalid.");
            }
            else if (m_searchBtn.contains(mouse)) {
                if (!hasVal) return fail("Enter value."), true;
                bool found = m_tree.search(val, m_searchPath);
                if (found) success("Found " + std::to_string(val));
                else fail("Not found.");
            }
            else if (m_delBtn.contains(mouse)) {
                if (!hasVal) return fail("Enter value."), true;
                if (m_tree.remove(val)) success("Deleted " + std::to_string(val));
                else fail("Not found.");
                m_searchPath.clear();
            }
            else if (m_minBtn.contains(mouse)) {
                if (m_tree.size() == 0) return fail("Tree empty."), true;
                success("Min: " + std::to_string(m_tree.getMin()));
            }
            else if (m_maxBtn.contains(mouse)) {
                if (m_tree.size() == 0) return fail("Tree empty."), true;
                success("Max: " + std::to_string(m_tree.getMax()));
            }
            else if (m_clearBtn.contains(mouse)) {
                m_tree.clear(); m_message = "Tree cleared."; m_msgColor = Theme::TextMuted;
                m_searchPath.clear(); m_highlightVal = -9999;
            }
            else if (m_travSelectorRect.contains(mouse)) {
                m_selTraversal = (m_selTraversal + 1) % 4;
            }
            else if (m_travBtn.contains(mouse)) {
                if (m_tree.size() == 0) return fail("Tree empty."), true;
                std::vector<int> res;
                if (m_selTraversal == 0) res = m_tree.inorder();
                else if (m_selTraversal == 1) res = m_tree.preorder();
                else if (m_selTraversal == 2) res = m_tree.postorder();
                else res = m_tree.levelOrder();

                m_traversalOutput = "";
                for (size_t i = 0; i < res.size(); ++i) {
                    m_traversalOutput += std::to_string(res[i]);
                    if (i < res.size() - 1) m_traversalOutput += " -> ";
                }
                success("Traversal generated.");
            }
            return true;
        }
    }

    if (const auto* kp = event.getIf<sf::Event::KeyPressed>()) {
        if (kp->code == sf::Keyboard::Key::Escape) {
            if (m_app) m_app->navigateTo(Section::Home);
            return true;
        }
    }
    return false;
}

void BSTScreen::drawHeader(sf::RenderTarget& target) const {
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

    sf::Text title(f, "Binary Search Tree", Theme::Section);
    title.setFillColor(Theme::TextPrimary);
    title.setStyle(sf::Text::Bold);
    title.setPosition({side + 28.f, 24.f});
    target.draw(title);

    sf::Text sub(f, "Insertion · Search · Deletion · Traversal", Theme::Small);
    sub.setFillColor(Theme::TextSecondary);
    sub.setPosition({side + 28.f, 48.f});
    target.draw(sub);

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

void BSTScreen::drawControls(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();

    auto drawBtn = [&](const sf::FloatRect& r, const std::string& label) {
        sf::RectangleShape bg({r.size.x, r.size.y});
        bg.setPosition(r.position);
        bg.setFillColor(Theme::CardBg);
        bg.setOutlineColor(Theme::Border);
        bg.setOutlineThickness(1.f);
        target.draw(bg);
        sf::Text t(f, label, Theme::Small);
        t.setFillColor(Theme::TextPrimary);
        auto b = t.getLocalBounds();
        t.setPosition({r.position.x + (r.size.x - b.size.x)*0.5f - b.position.x, r.position.y + (r.size.y - b.size.y)*0.5f - b.position.y});
        target.draw(t);
    };

    drawBtn(m_insBtn, "Insert");
    drawBtn(m_searchBtn, "Search");
    drawBtn(m_delBtn, "Delete");
    drawBtn(m_clearBtn, "Clear");
    drawBtn(m_minBtn, "Min");
    drawBtn(m_maxBtn, "Max");

    // Input box
    sf::RectangleShape tBg({m_inputRect.size.x, m_inputRect.size.y});
    tBg.setPosition(m_inputRect.position);
    tBg.setFillColor(Theme::CardBg);
    tBg.setOutlineColor(m_isTyping ? Theme::Accent : Theme::Border);
    tBg.setOutlineThickness(1.f);
    target.draw(tBg);

    sf::Text tVal(f, m_inputStr + (m_isTyping ? "|" : ""), Theme::Small);
    tVal.setFillColor(Theme::TextPrimary);
    tVal.setPosition({m_inputRect.position.x + 10.f, m_inputRect.position.y + 6.f});
    target.draw(tVal);

    // Traversal selector
    const char* travNames[] = {"Inorder", "Preorder", "Postorder", "Level-Order"};
    sf::RectangleShape selBg({m_travSelectorRect.size.x, m_travSelectorRect.size.y});
    selBg.setPosition(m_travSelectorRect.position);
    selBg.setFillColor(Theme::CardBg);
    selBg.setOutlineColor(Theme::Border);
    selBg.setOutlineThickness(1.f);
    target.draw(selBg);
    sf::Text travT(f, travNames[m_selTraversal], Theme::Small);
    travT.setFillColor(Theme::TextSecondary);
    travT.setPosition({m_travSelectorRect.position.x + 8.f, m_travSelectorRect.position.y + 6.f});
    target.draw(travT);
    
    drawBtn(m_travBtn, "Run Traversal");

    // Messages
    sf::Text msg(f, m_message, Theme::Small);
    msg.setFillColor(m_msgColor);
    msg.setPosition({m_inputRect.position.x, m_travSelectorRect.position.y + 40.f});
    target.draw(msg);

    if (!m_traversalOutput.empty()) {
        sf::Text out(f, "Out: " + m_traversalOutput, Theme::Small);
        out.setFillColor(sf::Color(120, 220, 160));
        out.setPosition({m_inputRect.position.x, m_travSelectorRect.position.y + 60.f});
        target.draw(out);
    }
}

void BSTScreen::drawNode(sf::RenderTarget& target, const RenderBSTNode& n, const sf::Font& f) const {
    float scale = m_renderScale;
    float radius = 22.f * scale;
    
    sf::Color fill = sf::Color(40, 60, 90);
    sf::Color outline = Theme::Border;
    
    if (n.isHighlight) { fill = sf::Color(255, 120, 90); outline = sf::Color(255, 150, 100); }
    else if (n.isSearchPath) { fill = sf::Color(255, 210, 90); outline = sf::Color(255, 230, 120); }
    else if (n.isNew) { fill = sf::Color(120, 220, 160); outline = sf::Color(150, 255, 180); }

    sf::CircleShape circle(radius);
    circle.setOrigin({radius, radius});
    circle.setPosition({n.x, n.y});
    circle.setFillColor(fill);
    circle.setOutlineColor(outline);
    circle.setOutlineThickness(2.f * scale); // Thinner border for smaller nodes
    target.draw(circle);

    // Scale font size dynamically based on the circle size, minimum 8px
    unsigned int fontSize = static_cast<unsigned int>(18.f * scale);
    if (fontSize < 8) fontSize = 8; 

    sf::Text valT(f, std::to_string(n.val), fontSize);
    valT.setFillColor(Theme::TextPrimary);
    auto b = valT.getLocalBounds();
    valT.setPosition({n.x - b.size.x*0.5f - b.position.x, n.y - b.size.y*0.5f - b.position.y - (2.f * scale)});
    target.draw(valT);
}
void BSTScreen::drawTree(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 24.f;
    const float top = Theme::HeaderHeight + 84.f + 34.f + 80.f;
    const float W = static_cast<float>(m_viewport.x);
    const float H = static_cast<float>(m_viewport.y);

    sf::FloatRect vizRect{{side + pad, top}, {W - side - pad * 2.f - 260.f, H - top - pad}};
    sf::RectangleShape bg({vizRect.size.x, vizRect.size.y});
    bg.setPosition(vizRect.position);
    bg.setFillColor(Theme::CardBg);
    bg.setOutlineColor(Theme::Border);
    bg.setOutlineThickness(1.f);
    target.draw(bg);

    if (m_tree.size() == 0 || m_renderNodes.empty()) {
        sf::Text empty(f, "Tree is empty", Theme::Body);
        empty.setFillColor(Theme::TextMuted);
        auto b = empty.getLocalBounds();
        empty.setPosition({vizRect.position.x + (vizRect.size.x - b.size.x)*0.5f, vizRect.position.y + vizRect.size.y*0.5f});
        target.draw(empty);
        return;
    }

    // Draw edges first
      struct DrawEnv {
        static void drawEdges(sf::RenderTarget& target, BSTNode* node, const std::map<int, sf::Vector2f>& pos, float scale) {
            if (!node) return;
            auto pit = pos.find(node->val);
            if (pit == pos.end()) return;
            sf::Vector2f pPos = pit->second;

            auto line = [&](BSTNode* child) {
                if (!child) return;
                auto cit = pos.find(child->val);
                if (cit == pos.end()) return;
                sf::Vector2f cPos = cit->second;
                
                float r = 22.f * scale; // Use the passed scale
                
                sf::VertexArray vline(sf::PrimitiveType::Lines, 2);
                vline[0].position = {pPos.x, pPos.y + r};
                vline[1].position = {cPos.x, cPos.y - r};
                vline[0].color = Theme::BorderStrong;
                vline[1].color = Theme::BorderStrong;
                target.draw(vline);
                drawEdges(target, child, pos, scale); // Pass scale recursively
            };
            line(node->left);
            line(node->right);
        }
    };
    // Pass m_renderScale into the function
    DrawEnv::drawEdges(target, m_tree.root(), m_nodePositions, m_renderScale);

    for (const auto& n : m_renderNodes) {
        drawNode(target, n, f);
    }
}

void BSTScreen::drawInfoPanel(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 24.f;
    const float W = static_cast<float>(m_viewport.x);
    const float H = static_cast<float>(m_viewport.y);
    const float top = Theme::HeaderHeight + 84.f + 34.f + 80.f;

    sf::FloatRect infoRect{{W - pad - 240.f, top}, {240.f, H - top - pad}};
    sf::RectangleShape bg({infoRect.size.x, infoRect.size.y});
    bg.setPosition(infoRect.position);
    bg.setFillColor(Theme::CardBg);
    bg.setOutlineColor(Theme::Border);
    bg.setOutlineThickness(1.f);
    target.draw(bg);

    float x = infoRect.position.x + 16.f;
    float y = infoRect.position.y + 16.f;

    sf::Text h(f, "BST Properties", Theme::Body);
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

    row("Size:", std::to_string(m_tree.size()));
    row("Height:", std::to_string(m_tree.height()));
    row("Root:", m_tree.size() > 0 ? std::to_string(m_tree.root()->val) : "-");
    y += 10.f;

    sf::Text desc(f, "Left subtree < Node < Right subtree.", Theme::Small);
    desc.setFillColor(Theme::TextSecondary);
    desc.setPosition({x, y});
    target.draw(desc);
    y += 24.f;

    sf::Text cTitle(f, "Time Complexities", Theme::Small);
    cTitle.setFillColor(Theme::TextMuted);
    cTitle.setPosition({x, y});
    target.draw(cTitle);
    y += 20.f;

    row("Search:", "O(log n)");
    row("Insert:", "O(log n)");
    row("Delete:", "O(log n)");
    row("Traversal:", "O(n)");
    y += 10.f;

    sf::Text warn(f, "* Worst case is O(n)\n  if tree is skewed.", Theme::Small);
    warn.setFillColor(sf::Color(255, 180, 100));
    warn.setPosition({x, y});
    target.draw(warn);
}


void BSTScreen::draw(sf::RenderTarget& target) const {
    computeLayout();          // Rebuilds m_renderNodes each frame
    drawHeader(target);
    drawControls(target);
    drawTree(target);
    drawInfoPanel(target);
}