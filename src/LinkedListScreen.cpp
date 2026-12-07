#include "LinkedListScreen.h"
#include "App.h"
#include "UITheme.h"
#include <sstream>
#include <cmath>
#include <algorithm>

LinkedListScreen::LinkedListScreen(App* app, const AssetManager* assets)
    : m_app(app) {
    m_assets = assets;
}

LinkedListScreen::~LinkedListScreen() = default;

void LinkedListScreen::onEnter() {
    layout();
    m_list.setType(ListType::Singly);
}

void LinkedListScreen::onResize(sf::Vector2u size) {
    m_viewport = size;
    layout();
}

void LinkedListScreen::layout() {
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 24.f;
    const float top = Theme::HeaderHeight + 84.f;
    const float W = static_cast<float>(m_viewport.x);

    m_backBtn = {{side + pad, 20.f}, {96.f, 32.f}};

    // Tabs
    m_tabRects[0] = {{side + pad, top - 8.f}, {90.f, 30.f}};
    m_tabRects[1] = {{side + pad + 96.f, top - 8.f}, {90.f, 30.f}};
    m_tabRects[2] = {{side + pad + 192.f, top - 8.f}, {110.f, 30.f}};

    // Row 2: Inputs & Buttons
    float y2 = top + 34.f;
    m_valInputRect = {{side + pad, y2}, {80.f, 30.f}};
    m_posInputRect = {{side + pad + 90.f, y2}, {60.f, 30.f}};
    
    float bx = side + pad + 160.f;
    m_insFrontBtn = {{bx, y2}, {100.f, 30.f}};
    m_insEndBtn   = {{bx + 110.f, y2}, {100.f, 30.f}};
    m_insPosBtn   = {{bx + 220.f, y2}, {100.f, 30.f}};
    m_delFrontBtn = {{bx + 330.f, y2}, {100.f, 30.f}};
    m_delEndBtn   = {{bx + 440.f, y2}, {100.f, 30.f}};
    m_delPosBtn   = {{bx + 550.f, y2}, {100.f, 30.f}};
    
    float y3 = y2 + 40.f;
    m_searchBtn   = {{bx, y3}, {100.f, 30.f}};
    m_updateBtn   = {{bx + 110.f, y3}, {100.f, 30.f}};
    m_clearBtn    = {{bx + 220.f, y3}, {100.f, 30.f}};
}

void LinkedListScreen::update(float dt, sf::Vector2f mouse) {
    (void)mouse;
    if (m_isAnimating) {
        m_animTime += dt;
        if (m_animTime >= m_animDuration) {
            m_isAnimating = false;
            m_highlightIdx = -1;
            m_searchingIdx = -1;
            m_animInsertPos = -1;
        }
    }
}

bool LinkedListScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse) {
    // Typing input
    if (m_isTypingVal || m_isTypingPos) {
        if (const auto* t = event.getIf<sf::Event::TextEntered>()) {
            if (t->unicode == 8) { // Backspace
                if (m_isTypingVal && !m_valInputStr.empty()) m_valInputStr.pop_back();
                if (m_isTypingPos && !m_posInputStr.empty()) m_posInputStr.pop_back();
            } else if (t->unicode >= '0' && t->unicode <= '9') {
                if (m_isTypingVal && m_valInputStr.length() < 5) m_valInputStr += static_cast<char>(t->unicode);
                if (m_isTypingPos && m_posInputStr.length() < 3) m_posInputStr += static_cast<char>(t->unicode);
            }
            return true;
        }
        if (const auto* kp = event.getIf<sf::Event::KeyPressed>()) {
            if (kp->code == sf::Keyboard::Key::Enter) { m_isTypingVal = false; m_isTypingPos = false; return true; }
        }
    }

    if (const auto* mb = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mb->button == sf::Mouse::Button::Left) {
            m_isTypingVal = m_valInputRect.contains(mouse);
            m_isTypingPos = m_posInputRect.contains(mouse);
            if (m_isTypingVal || m_isTypingPos) return true;

            if (m_backBtn.contains(mouse)) {
                if (m_app) m_app->navigateTo(Section::Home);
                return true;
            }

            // Tabs
            if (m_tabRects[0].contains(mouse)) { m_list.setType(ListType::Singly); return true; }
            if (m_tabRects[1].contains(mouse)) { m_list.setType(ListType::Doubly); return true; }
            if (m_tabRects[2].contains(mouse)) { m_list.setType(ListType::Circular); return true; }

            if (m_isAnimating) return true;

            int val = 0, pos = 0;
            bool hasVal = false, hasPos = false;
            try { if (!m_valInputStr.empty()) { val = std::stoi(m_valInputStr); hasVal = true; } } catch (...) {}
            try { if (!m_posInputStr.empty()) { pos = std::stoi(m_posInputStr); hasPos = true; } } catch (...) {}

            auto fail = [&](const std::string& msg) {
                m_message = msg; m_msgColor = sf::Color(255, 120, 90);
            };
            auto success = [&](const std::string& msg) {
                m_message = msg; m_msgColor = sf::Color(120, 220, 160);
            };

            // Operations
            if (m_insFrontBtn.contains(mouse)) {
                if (!hasVal) return fail("Enter value."), true;
                m_list.insertFront(val); success("Inserted at front.");
                m_highlightIdx = 0; m_isAnimating = true; m_animTime = 0.f;
            }
            else if (m_insEndBtn.contains(mouse)) {
                if (!hasVal) return fail("Enter value."), true;
                m_list.insertEnd(val); success("Inserted at end.");
                m_highlightIdx = m_list.size() - 1; m_isAnimating = true; m_animTime = 0.f;
            }
            else if (m_insPosBtn.contains(mouse)) {
                if (!hasVal || !hasPos) return fail("Enter value & pos."), true;
                if (m_list.insertPos(val, pos)) {
                    success("Inserted at pos " + std::to_string(pos));
                    m_highlightIdx = pos; m_isAnimating = true; m_animTime = 0.f;
                } else fail("Invalid pos.");
            }
            else if (m_delFrontBtn.contains(mouse)) {
                if (m_list.deleteFront()) { success("Deleted front."); m_highlightIdx = 0; m_isAnimating = true; m_animTime = 0.f; }
                else fail("List empty.");
            }
            else if (m_delEndBtn.contains(mouse)) {
                if (m_list.deleteEnd()) { success("Deleted end."); m_highlightIdx = m_list.size() - 1; m_isAnimating = true; m_animTime = 0.f; }
                else fail("List empty.");
            }
            else if (m_delPosBtn.contains(mouse)) {
                if (!hasPos) return fail("Enter pos."), true;
                if (m_list.deletePos(pos)) { success("Deleted pos " + std::to_string(pos)); m_highlightIdx = pos; m_isAnimating = true; m_animTime = 0.f; }
                else fail("Invalid pos.");
            }
            else if (m_searchBtn.contains(mouse)) {
                if (!hasVal) return fail("Enter value."), true;
                int found = -1;
                if (m_list.search(val, found)) { success("Found at pos " + std::to_string(found)); m_searchingIdx = found; m_isAnimating = true; m_animTime = 0.f; }
                else fail("Not found.");
            }
            else if (m_updateBtn.contains(mouse)) {
                if (!hasVal || !hasPos) return fail("Enter value & pos."), true;
                if (m_list.updatePos(pos, val)) { success("Updated pos " + std::to_string(pos)); m_highlightIdx = pos; m_isAnimating = true; m_animTime = 0.f; }
                else fail("Invalid pos.");
            }
            else if (m_clearBtn.contains(mouse)) {
                m_list.clear(); m_message = "List cleared."; m_msgColor = Theme::TextMuted;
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

void LinkedListScreen::drawHeader(sf::RenderTarget& target) const {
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

    sf::Text title(f, "Linked List Visualizer", Theme::Section);
    title.setFillColor(Theme::TextPrimary);
    title.setStyle(sf::Text::Bold);
    title.setPosition({side + 28.f, 24.f});
    target.draw(title);

    sf::Text sub(f, "Singly, Doubly, and Circular Lists", Theme::Small);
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
    backTxt.setPosition({
        m_backBtn.position.x + (m_backBtn.size.x - b.size.x) * 0.5f - b.position.x,
        m_backBtn.position.y + (m_backBtn.size.y - b.size.y) * 0.5f - b.position.y
    });
    target.draw(backTxt);
}

void LinkedListScreen::drawControls(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();

    const char* tabs[3] = {"Singly", "Doubly", "Circular"};
    for (int i = 0; i < 3; ++i) {
        bool active = (static_cast<int>(m_list.type()) == i);
        auto& r = m_tabRects[i];
        sf::RectangleShape bg({r.size.x, r.size.y});
        bg.setPosition(r.position);
        bg.setFillColor(active ? Theme::AccentSoft : Theme::CardBg);
        bg.setOutlineColor(active ? Theme::Accent : Theme::Border);
        bg.setOutlineThickness(1.f);
        target.draw(bg);
        sf::Text t(f, tabs[i], Theme::Small);
        t.setFillColor(active ? Theme::Accent : Theme::TextSecondary);
        auto b = t.getLocalBounds();
        t.setPosition({r.position.x + (r.size.x - b.size.x)*0.5f - b.position.x, r.position.y + (r.size.y - b.size.y)*0.5f - b.position.y});
        target.draw(t);
    }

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

    drawBtn(m_insFrontBtn, "Ins Front");
    drawBtn(m_insEndBtn, "Ins End");
    drawBtn(m_insPosBtn, "Ins Pos");
    drawBtn(m_delFrontBtn, "Del Front");
    drawBtn(m_delEndBtn, "Del End");
    drawBtn(m_delPosBtn, "Del Pos");
    drawBtn(m_searchBtn, "Search");
    drawBtn(m_updateBtn, "Update");
    drawBtn(m_clearBtn, "Clear");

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
        t.setPosition({r.position.x + 8.f, r.position.y + 6.f});
        target.draw(t);
    };
    drawInput(m_valInputRect, m_valInputStr, "Val", m_isTypingVal);
    drawInput(m_posInputRect, m_posInputStr, "Pos", m_isTypingPos);

    sf::Text msg(f, m_message, Theme::Small);
    msg.setFillColor(m_msgColor);
    msg.setPosition({m_valInputRect.position.x, m_clearBtn.position.y + 40.f});
    target.draw(msg);
}

void LinkedListScreen::drawVisualizer(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 24.f;
    const float top = Theme::HeaderHeight + 84.f + 34.f + 80.f;
    const float W = static_cast<float>(m_viewport.x);
    const float H = static_cast<float>(m_viewport.y);

    sf::FloatRect vizRect{{side + pad, top}, {W - side - pad * 2.f - 280.f, H - top - pad}};
    sf::RectangleShape bg({vizRect.size.x, vizRect.size.y});
    bg.setPosition(vizRect.position);
    bg.setFillColor(Theme::CardBg);
    bg.setOutlineColor(Theme::Border);
    bg.setOutlineThickness(1.f);
    target.draw(bg);

    auto nodes = m_list.getRenderNodes();
    if (nodes.empty()) {
        sf::Text empty(f, "List is empty", Theme::Body);
        empty.setFillColor(Theme::TextMuted);
        auto b = empty.getLocalBounds();
        empty.setPosition({vizRect.position.x + (vizRect.size.x - b.size.x)*0.5f, vizRect.position.y + vizRect.size.y*0.5f});
        target.draw(empty);
        return;
    }

    const float boxW = 60.f;
    const float boxH = 40.f;
    const float gap = 40.f; // Space for arrows
    
    // Center the list
    float totalW = nodes.size() * boxW + (nodes.size() - 1) * gap;
    float startX = vizRect.position.x + vizRect.size.x * 0.5f - totalW * 0.5f;
    float baseY = vizRect.position.y + vizRect.size.y * 0.5f;

    for (size_t i = 0; i < nodes.size(); ++i) {
        float x = startX + i * (boxW + gap);
        float y = baseY;

        // Animation offsets
        float animScale = 1.f;
        float alpha = 255.f;
        if (m_isAnimating && static_cast<int>(i) == m_highlightIdx) {
            float t = m_animTime / m_animDuration;
            animScale = 1.f + std::sin(t * 3.14159f) * 0.2f; // Pulse
        }
        if (m_isAnimating && static_cast<int>(i) == m_searchingIdx) {
            animScale = 1.15f;
            y -= 10.f;
        }

        sf::RectangleShape box({boxW * animScale, boxH * animScale});
        box.setOrigin({boxW * animScale * 0.5f, boxH * animScale * 0.5f});
        box.setPosition({x + boxW * 0.5f, y + boxH * 0.5f});
        
        sf::Color fill = Theme::Accent;
        if (nodes[i].isHighlight) fill = sf::Color(255, 120, 90);
        if (nodes[i].isSearching) fill = sf::Color(255, 210, 90);
        if (static_cast<int>(i) == m_highlightIdx) fill = sf::Color(255, 120, 90);
        if (static_cast<int>(i) == m_searchingIdx) fill = sf::Color(255, 210, 90);
        
        box.setFillColor(sf::Color(fill.r, fill.g, fill.b, static_cast<std::uint8_t>(alpha)));
        target.draw(box);

        // Value
        sf::Text valT(f, std::to_string(nodes[i].data), Theme::Body);
        valT.setFillColor(sf::Color(255, 255, 255, static_cast<std::uint8_t>(alpha)));
        auto b = valT.getLocalBounds();
        valT.setPosition({x + (boxW - b.size.x)*0.5f - b.position.x, y + (boxH - b.size.y)*0.5f - b.position.y - 4.f});
        target.draw(valT);

        // Arrows
        if (i < nodes.size() - 1) {
            float ax = x + boxW;
            float ay = y + boxH * 0.5f;
            
            sf::VertexArray line(sf::PrimitiveType::Lines, 2);
            line[0].position = {ax, ay};
            line[1].position = {ax + gap, ay};
            line[0].color = Theme::TextMuted;
            line[1].color = Theme::TextMuted;
            target.draw(line);

            // Arrowhead
            sf::ConvexShape arrow;
            arrow.setPointCount(3);
            arrow.setPoint(0, {ax + gap, ay});
            arrow.setPoint(1, {ax + gap - 8.f, ay - 5.f});
            arrow.setPoint(2, {ax + gap - 8.f, ay + 5.f});
            arrow.setFillColor(Theme::TextMuted);
            target.draw(arrow);

            // Doubly: draw backward arrow
            if (m_list.type() == ListType::Doubly) {
                float ay2 = y + boxH * 0.5f - 12.f;
                sf::VertexArray line2(sf::PrimitiveType::Lines, 2);
                line2[0].position = {ax + gap, ay2};
                line2[1].position = {ax, ay2};
                line2[0].color = Theme::AccentSoft;
                line2[1].color = Theme::AccentSoft;
                target.draw(line2);

                sf::ConvexShape arrow2;
                arrow2.setPointCount(3);
                arrow2.setPoint(0, {ax, ay2});
                arrow2.setPoint(1, {ax + 8.f, ay2 - 5.f});
                arrow2.setPoint(2, {ax + 8.f, ay2 + 5.f});
                arrow2.setFillColor(Theme::AccentSoft);
                target.draw(arrow2);
            }
        }

        // Pointers (HEAD / TAIL)
        if (nodes[i].isHead) {
            sf::Text headT(f, "HEAD", Theme::Small);
            headT.setFillColor(Theme::Accent);
            auto hb = headT.getLocalBounds();
            headT.setPosition({x + (boxW - hb.size.x)*0.5f - hb.position.x, y - 24.f});
            target.draw(headT);
        }
        if (nodes[i].isTail && m_list.type() != ListType::Singly) {
            sf::Text tailT(f, "TAIL", Theme::Small);
            tailT.setFillColor(sf::Color(255, 120, 90));
            auto tb = tailT.getLocalBounds();
            tailT.setPosition({x + (boxW - tb.size.x)*0.5f - tb.position.x, y + boxH + 8.f});
            target.draw(tailT);
        }
    }

    // Circular connection
    if (m_list.type() == ListType::Circular && nodes.size() > 1) {
        float lastX = startX + (nodes.size() - 1) * (boxW + gap) + boxW * 0.5f;
        float firstX = startX + boxW * 0.5f;
        float topY = baseY - 30.f;

        sf::VertexArray path(sf::PrimitiveType::LineStrip, 4);
        path[0].position = {lastX, baseY};
        path[1].position = {lastX, topY};
        path[2].position = {firstX, topY};
        path[3].position = {firstX, baseY};
        for (int i = 0; i < 4; ++i) path[i].color = Theme::AccentSoft;
        target.draw(path);

        sf::ConvexShape arrow;
        arrow.setPointCount(3);
        arrow.setPoint(0, {firstX, baseY});
        arrow.setPoint(1, {firstX - 5.f, baseY - 8.f});
        arrow.setPoint(2, {firstX + 5.f, baseY - 8.f});
        arrow.setFillColor(Theme::AccentSoft);
        target.draw(arrow);
    }
}

void LinkedListScreen::drawInfoPanel(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 24.f;
    const float W = static_cast<float>(m_viewport.x);
    const float H = static_cast<float>(m_viewport.y);
    const float top = Theme::HeaderHeight + 84.f + 34.f + 80.f;

    sf::FloatRect infoRect{{W - pad - 260.f, top}, {260.f, H - top - pad}};
    sf::RectangleShape bg({infoRect.size.x, infoRect.size.y});
    bg.setPosition(infoRect.position);
    bg.setFillColor(Theme::CardBg);
    bg.setOutlineColor(Theme::Border);
    bg.setOutlineThickness(1.f);
    target.draw(bg);

    float x = infoRect.position.x + 16.f;
    float y = infoRect.position.y + 16.f;

    std::string title = "Singly Linked List";
    if (m_list.type() == ListType::Doubly) title = "Doubly Linked List";
    if (m_list.type() == ListType::Circular) title = "Circular Linked List";

    sf::Text h(f, title, Theme::Body);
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
        vt.setPosition({x + 130.f, y});
        target.draw(vt);
        y += 18.f;
    };

    row("Size:", std::to_string(m_list.size()));
    row("Type:", m_list.type() == ListType::Singly ? "Forward" : "Bi-directional");
    y += 10.f;

    sf::Text desc(f, "", Theme::Small);
    if (m_list.type() == ListType::Singly) {
        desc.setString("Nodes link in one direction.\nHead points to first node.\nLast node points to null.");
    } else if (m_list.type() == ListType::Doubly) {
        desc.setString("Nodes link in both directions.\nHead and Tail pointers.\nEach node has prev & next.");
    } else {
        desc.setString("Last node points back to first.\nNo null pointer.\nTraversal must stop at head.");
    }
    desc.setFillColor(Theme::TextSecondary);
    desc.setPosition({x, y});
    target.draw(desc);
    y += 60.f;

    sf::Text cTitle(f, "Time Complexities", Theme::Small);
    cTitle.setFillColor(Theme::TextMuted);
    cTitle.setPosition({x, y});
    target.draw(cTitle);
    y += 20.f;

    row("Ins Front:", "O(1)");
    row("Ins End:", m_list.type() == ListType::Singly ? "O(n)" : "O(1)");
    row("Del Front:", "O(1)");
    row("Del End:", m_list.type() == ListType::Singly ? "O(n)" : "O(1)");
    row("Search:", "O(n)");
    row("Access Pos:", "O(n)");
}

void LinkedListScreen::draw(sf::RenderTarget& target) const {
    drawHeader(target);
    drawControls(target);
    drawVisualizer(target);
    drawInfoPanel(target);
}