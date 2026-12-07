#include "StackQueueScreen.h"
#include "App.h"
#include "UITheme.h"
#include <sstream>
#include <cmath>     // <-- Add this for std::sin
#include <cstdint> 

StackQueueScreen::StackQueueScreen(App* app, const AssetManager* assets)
    : m_app(app) {
    m_assets = assets;
}

StackQueueScreen::~StackQueueScreen() = default;

void StackQueueScreen::onEnter() { layout(); }

void StackQueueScreen::onResize(sf::Vector2u size) {
    m_viewport = size;
    layout();
}

void StackQueueScreen::layout() {
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 24.f;
    const float top = Theme::HeaderHeight + 84.f;
    const float W = static_cast<float>(m_viewport.x);

    m_backBtn = {{side + pad, 20.f}, {96.f, 32.f}};

    // Tabs
    m_tabRects[0] = {{side + pad, top - 8.f}, {120.f, 30.f}};
    m_tabRects[1] = {{side + pad + 126.f, top - 8.f}, {120.f, 30.f}};

    // Controls Row
    float y2 = top + 34.f;
    m_inputRect = {{side + pad, y2}, {100.f, 30.f}};
    
    float btnX = side + pad + 110.f;
    m_pushBtn  = {{btnX, y2}, {70.f, 30.f}};
    m_popBtn   = {{btnX + 80.f, y2}, {70.f, 30.f}};
    m_peekBtn  = {{btnX + 160.f, y2}, {70.f, 30.f}};
    m_clearBtn = {{btnX + 240.f, y2}, {80.f, 30.f}};
}

void StackQueueScreen::startAnimation(float duration) {
    m_animTime = 0.f;
    m_animDuration = duration;
    m_isAnimating = true;
}

void StackQueueScreen::tickAnimation(float dt) {
    if (!m_isAnimating) return;
    m_animTime += dt;
    if (m_animTime >= m_animDuration) {
        m_isAnimating = false;
        m_animTime = 0.f;
        m_animType = AnimType::None;
    }
}

void StackQueueScreen::update(float dt, sf::Vector2f mouse) {
    (void)mouse;
    tickAnimation(dt);
}

bool StackQueueScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse) {
    // Typing input
    if (m_isTyping) {
        if (const auto* t = event.getIf<sf::Event::TextEntered>()) {
            if (t->unicode == 8) { // Backspace
                if (!m_inputStr.empty()) m_inputStr.pop_back();
            } else if (t->unicode >= '0' && t->unicode <= '9') {
                if (m_inputStr.length() < 5) m_inputStr += static_cast<char>(t->unicode);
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

            if (m_tabRects[0].contains(mouse)) { m_mode = 0; return true; }
            if (m_tabRects[1].contains(mouse)) { m_mode = 1; return true; }

            if (m_clearBtn.contains(mouse)) {
                if (m_mode == 0) m_stack.clear();
                else m_queue.clear();
                m_message = "Cleared.";
                m_msgColor = Theme::TextMuted;
                m_animType = AnimType::None;
                m_isAnimating = false;
                return true;
            }

            if (m_isAnimating) return true; // Prevent spamming during animation

            int val = 0;
            bool hasVal = false;
            if (!m_inputStr.empty()) {
                try { val = std::stoi(m_inputStr); hasVal = true; } catch (...) { hasVal = false; }
            }

            // --- STACK LOGIC ---
            if (m_mode == 0) {
                if (m_pushBtn.contains(mouse)) {
                    if (!hasVal) { m_message = "Enter a number."; m_msgColor = sf::Color(255, 120, 90); return true; }
                    if (m_stack.push(val)) {
                        m_message = "Pushed " + std::to_string(val);
                        m_msgColor = sf::Color(120, 220, 160);
                        m_animType = AnimType::Insert;
                        m_animElementVal = val;
                        startAnimation(0.3f);
                    } else {
                        m_message = "Stack Overflow!"; m_msgColor = sf::Color(255, 120, 90);
                    }
                }
                else if (m_popBtn.contains(mouse)) {
                    if (m_stack.isEmpty()) { m_message = "Stack Underflow!"; m_msgColor = sf::Color(255, 120, 90); return true; }
                    m_animElementVal = m_stack.peek();
                    m_stack.pop();
                    m_message = "Popped " + std::to_string(m_animElementVal);
                    m_msgColor = Theme::TextPrimary;
                    m_animType = AnimType::Remove;
                    startAnimation(0.3f);
                }
                else if (m_peekBtn.contains(mouse)) {
                    if (m_stack.isEmpty()) { m_message = "Stack is empty."; m_msgColor = sf::Color(255, 120, 90); return true; }
                    m_message = "Peek: " + std::to_string(m_stack.peek());
                    m_msgColor = sf::Color(255, 210, 90);
                    m_animType = AnimType::Highlight;
                    startAnimation(0.8f);
                }
            }
            // --- QUEUE LOGIC ---
            else {
                if (m_pushBtn.contains(mouse)) { // Enqueue
                    if (!hasVal) { m_message = "Enter a number."; m_msgColor = sf::Color(255, 120, 90); return true; }
                    if (m_queue.enqueue(val)) {
                        m_message = "Enqueued " + std::to_string(val);
                        m_msgColor = sf::Color(120, 220, 160);
                        m_animType = AnimType::Insert;
                        m_animElementVal = val;
                        startAnimation(0.3f);
                    } else {
                        m_message = "Queue Overflow!"; m_msgColor = sf::Color(255, 120, 90);
                    }
                }
                else if (m_popBtn.contains(mouse)) { // Dequeue
                    if (m_queue.isEmpty()) { m_message = "Queue Underflow!"; m_msgColor = sf::Color(255, 120, 90); return true; }
                    m_animElementVal = m_queue.front();
                    m_queue.dequeue();
                    m_message = "Dequeued " + std::to_string(m_animElementVal);
                    m_msgColor = Theme::TextPrimary;
                    m_animType = AnimType::Remove;
                    startAnimation(0.3f);
                }
                else if (m_peekBtn.contains(mouse)) { // Front / Rear
                    if (m_queue.isEmpty()) { m_message = "Queue is empty."; m_msgColor = sf::Color(255, 120, 90); return true; }
                    m_message = "Front: " + std::to_string(m_queue.front()) + " | Rear: " + std::to_string(m_queue.rear());
                    m_msgColor = sf::Color(255, 210, 90);
                    m_animType = AnimType::Highlight;
                    startAnimation(0.8f);
                }
            }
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

void StackQueueScreen::drawHeader(sf::RenderTarget& target) const {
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

    sf::Text title(f, "Stack & Queue", Theme::Section);
    title.setFillColor(Theme::TextPrimary);
    title.setStyle(sf::Text::Bold);
    title.setPosition({side + 28.f, 24.f});
    target.draw(title);

    sf::Text sub(f, "LIFO & FIFO Data Structures", Theme::Small);
    sub.setFillColor(Theme::TextSecondary);
    sub.setPosition({side + 28.f, 48.f});
    target.draw(sub);

    sf::RectangleShape backBg({m_backBtn.size.x, m_backBtn.size.y});
    backBg.setPosition(m_backBtn.position);
    backBg.setFillColor(m_backHovered ? Theme::CardHover : Theme::CardBg);
    backBg.setOutlineColor(Theme::Border);
    backBg.setOutlineThickness(1.f);
    target.draw(backBg);

    sf::Text backTxt(f, "< Back", Theme::Small);
    backTxt.setFillColor(m_backHovered ? Theme::Accent : Theme::TextSecondary);
    auto b = backTxt.getLocalBounds();
    backTxt.setPosition({
        m_backBtn.position.x + (m_backBtn.size.x - b.size.x) * 0.5f - b.position.x,
        m_backBtn.position.y + (m_backBtn.size.y - b.size.y) * 0.5f - b.position.y
    });
    target.draw(backTxt);
}

void StackQueueScreen::drawControls(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();

    // Tabs
    const char* tabNames[2] = {"Stack", "Queue"};
    for (int i = 0; i < 2; ++i) {
        bool active = (m_mode == i);
        auto& r = m_tabRects[i];
        sf::RectangleShape bg({r.size.x, r.size.y});
        bg.setPosition(r.position);
        bg.setFillColor(active ? Theme::AccentSoft : Theme::CardBg);
        bg.setOutlineColor(active ? Theme::Accent : Theme::Border);
        bg.setOutlineThickness(1.f);
        target.draw(bg);

        sf::Text t(f, tabNames[i], Theme::Small);
        t.setFillColor(active ? Theme::Accent : Theme::TextSecondary);
        auto b = t.getLocalBounds();
        t.setPosition({
            r.position.x + (r.size.x - b.size.x) * 0.5f - b.position.x,
            r.position.y + (r.size.y - b.size.y) * 0.5f - b.position.y
        });
        target.draw(t);
    }

    // Buttons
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
        t.setPosition({
            r.position.x + (r.size.x - b.size.x) * 0.5f - b.position.x,
            r.position.y + (r.size.y - b.size.y) * 0.5f - b.position.y
        });
        target.draw(t);
    };

    std::string op1 = (m_mode == 0) ? "Push" : "Enqueue";
    std::string op2 = (m_mode == 0) ? "Pop" : "Dequeue";
    std::string op3 = (m_mode == 0) ? "Peek" : "Front/Rear";

    drawBtn(m_pushBtn, op1);
    drawBtn(m_popBtn, op2);
    drawBtn(m_peekBtn, op3);
    drawBtn(m_clearBtn, "Clear");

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

    // Status message
    sf::Text msg(f, m_message, Theme::Small);
    msg.setFillColor(m_msgColor);
    msg.setPosition({m_inputRect.position.x, m_inputRect.position.y + 40.f});
    target.draw(msg);
}

void StackQueueScreen::drawStackVisualizer(sf::RenderTarget& target) const {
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

    const float boxW = 140.f;
    const float boxH = 40.f;
    const float gap = 8.f;
    float startX = vizRect.position.x + vizRect.size.x * 0.5f - boxW * 0.5f;
    float baseY = vizRect.position.y + vizRect.size.y - 40.f;

    // Draw Stack base
    sf::RectangleShape line({boxW + 20.f, 4.f});
    line.setPosition({startX - 10.f, baseY + 2.f});
    line.setFillColor(Theme::BorderStrong);
    target.draw(line);

    const auto& data = m_stack.data();
    int cap = m_stack.capacity();
    
    for (int i = 0; i < cap; ++i) {
        float y = baseY - (i + 1) * (boxH + gap);
        
        // Draw slot outline
        sf::RectangleShape slot({boxW, boxH});
        slot.setPosition({startX, y});
        slot.setFillColor(sf::Color::Transparent);
        slot.setOutlineColor(Theme::Border);
        slot.setOutlineThickness(1.f);
        target.draw(slot);

        if (i < static_cast<int>(data.size())) {
            bool isTop = (i == static_cast<int>(data.size()) - 1);
            
            // Animation offsets
            float animY = 0.f;
            float alpha = 255.f;
            if (m_isAnimating && i == static_cast<int>(data.size()) - 1 && m_animType == AnimType::Insert) {
                animY = -100.f * (1.f - (m_animTime / m_animDuration));
                alpha = 255.f * (m_animTime / m_animDuration);
            }

            sf::Color fill = isTop ? Theme::Accent : sf::Color(40, 60, 90);
            if (m_isAnimating && isTop && m_animType == AnimType::Highlight) {
                // Pulse effect
                float pulse = (std::sin(m_animTime * 15.f) + 1.f) * 0.5f;
                fill = sf::Color(255, 210, 90 + 50 * pulse);
            }

            sf::RectangleShape box({boxW, boxH});
            box.setPosition({startX, y + animY});
            box.setFillColor(sf::Color(fill.r, fill.g, fill.b, static_cast<std::uint8_t>(alpha)));
            target.draw(box);

            sf::Text valT(f, std::to_string(data[i]), Theme::Body);
            valT.setFillColor(Theme::TextPrimary);
            auto b = valT.getLocalBounds();
            valT.setPosition({startX + (boxW - b.size.x) * 0.5f - b.position.x, 
                              y + animY + (boxH - b.size.y) * 0.5f - b.position.y - 4.f});
            valT.setFillColor(sf::Color(255, 255, 255, static_cast<std::uint8_t>(alpha)));
            target.draw(valT);

            if (isTop) {
                sf::Text topT(f, "TOP ->", Theme::Small);
                topT.setFillColor(Theme::Accent);
                topT.setPosition({startX - 65.f, y + animY + 10.f});
                target.draw(topT);
            }
        }
    }

    // Pop animation (floating up and fading)
    if (m_isAnimating && m_animType == AnimType::Remove) {
        float t = m_animTime / m_animDuration;
        float yOffset = -100.f * t;
        float alpha = 255.f * (1.f - t);
        float y = baseY - (m_stack.size() + 1) * (boxH + gap);

        sf::RectangleShape box({boxW, boxH});
        box.setPosition({startX, y + yOffset});
        box.setFillColor(sf::Color(255, 120, 90, static_cast<std::uint8_t>(alpha)));
        target.draw(box);

        sf::Text valT(f, std::to_string(m_animElementVal), Theme::Body);
        valT.setFillColor(sf::Color(255, 255, 255, static_cast<std::uint8_t>(alpha)));
        auto b = valT.getLocalBounds();
        valT.setPosition({startX + (boxW - b.size.x) * 0.5f - b.position.x, 
                          y + yOffset + (boxH - b.size.y) * 0.5f - b.position.y - 4.f});
        target.draw(valT);
    }
}

void StackQueueScreen::drawQueueVisualizer(sf::RenderTarget& target) const {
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

    const float boxW = 60.f;
    const float boxH = 50.f;
    const float gap = 8.f;
    int cap = m_queue.capacity();
    
    float totalW = cap * boxW + (cap - 1) * gap;
    float startX = vizRect.position.x + vizRect.size.x * 0.5f - totalW * 0.5f;
    float baseY = vizRect.position.y + vizRect.size.y * 0.5f - boxH * 0.5f;

    const auto& data = m_queue.raw();
    int frontIdx = m_queue.getFrontIdx();
    int rearIdx = m_queue.getRearIdx();
    bool isFull = m_queue.size() == cap;

    for (int i = 0; i < cap; ++i) {
        float x = startX + i * (boxW + gap);

        sf::RectangleShape slot({boxW, boxH});
        slot.setPosition({x, baseY});
        slot.setFillColor(sf::Color::Transparent);
        slot.setOutlineColor(Theme::Border);
        slot.setOutlineThickness(1.f);
        target.draw(slot);

        // Indices
        sf::Text idxT(f, std::to_string(i), 10);
        idxT.setFillColor(Theme::TextMuted);
        auto b = idxT.getLocalBounds();
        idxT.setPosition({x + (boxW - b.size.x) * 0.5f - b.position.x, baseY + boxH + 6.f});
        target.draw(idxT);

        bool hasData = false;
        int val = 0;

        if (!m_queue.isEmpty()) {
            if (frontIdx <= rearIdx) {
                hasData = (i >= frontIdx && i <= rearIdx);
            } else {
                hasData = (i >= frontIdx || i <= rearIdx);
            }
        }

        if (hasData) {
            val = data[i];
            sf::Color fill = sf::Color(40, 60, 90);
            if (i == frontIdx) fill = Theme::Accent;
            if (isFull) fill = sf::Color(180, 100, 100); // warning full

            float animX = 0.f;
            float alpha = 255.f;

            if (m_isAnimating) {
                if (i == rearIdx && m_animType == AnimType::Insert) {
                    // Drop in from top
                    float t = m_animTime / m_animDuration;
                    animX = 0.f; // Just fade/scale in
                    alpha = 255.f * t;
                }
                if (m_animType == AnimType::Highlight) {
                    float pulse = (std::sin(m_animTime * 15.f) + 1.f) * 0.5f;
                    if (i == frontIdx) fill = sf::Color(255, 210, 90 + 50 * pulse);
                }
            }

            sf::RectangleShape box({boxW, boxH});
            box.setPosition({x, baseY});
            box.setFillColor(sf::Color(fill.r, fill.g, fill.b, static_cast<std::uint8_t>(alpha)));
            target.draw(box);

            sf::Text valT(f, std::to_string(val), Theme::Body);
            valT.setFillColor(sf::Color(255, 255, 255, static_cast<std::uint8_t>(alpha)));
            auto bv = valT.getLocalBounds();
            valT.setPosition({x + (boxW - bv.size.x) * 0.5f - bv.position.x, 
                              baseY + (boxH - bv.size.y) * 0.5f - bv.position.y - 4.f});
            target.draw(valT);

            if (i == frontIdx) {
                sf::Text ptr(f, "FRONT", Theme::Small);
                ptr.setFillColor(Theme::Accent);
                auto bp = ptr.getLocalBounds();
                ptr.setPosition({x + (boxW - bp.size.x) * 0.5f - bp.position.x, baseY - 24.f});
                target.draw(ptr);
            }
            if (i == rearIdx && frontIdx != rearIdx) {
                sf::Text ptr(f, "REAR", Theme::Small);
                ptr.setFillColor(sf::Color(255, 120, 90));
                auto bp = ptr.getLocalBounds();
                ptr.setPosition({x + (boxW - bp.size.x) * 0.5f - bp.position.x, baseY - 24.f});
                target.draw(ptr);
            }
        }
    }

    // Dequeue floating animation
    if (m_isAnimating && m_animType == AnimType::Remove) {
        float t = m_animTime / m_animDuration;
        float yOffset = -60.f * t;
        float alpha = 255.f * (1.f - t);
        float x = startX + frontIdx * (boxW + gap);

        sf::RectangleShape box({boxW, boxH});
        box.setPosition({x, baseY + yOffset});
        box.setFillColor(sf::Color(255, 120, 90, static_cast<std::uint8_t>(alpha)));
        target.draw(box);

        sf::Text valT(f, std::to_string(m_animElementVal), Theme::Body);
        valT.setFillColor(sf::Color(255, 255, 255, static_cast<std::uint8_t>(alpha)));
        auto b = valT.getLocalBounds();
        valT.setPosition({x + (boxW - b.size.x) * 0.5f - b.position.x, 
                          baseY + yOffset + (boxH - b.size.y) * 0.5f - b.position.y - 4.f});
        target.draw(valT);
    }
}

void StackQueueScreen::drawInfoPanel(sf::RenderTarget& target) const {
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

    sf::Text h(f, m_mode == 0 ? "Stack Info" : "Queue Info", Theme::Body);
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

    if (m_mode == 0) {
        row("Size:", std::to_string(m_stack.size()));
        row("Capacity:", std::to_string(m_stack.capacity()));
        row("Empty:", m_stack.isEmpty() ? "True" : "False");
        row("Top Value:", m_stack.isEmpty() ? "-" : std::to_string(m_stack.peek()));
        y += 10.f;
        
        sf::Text desc(f, "LIFO: Last In, First Out.", Theme::Small);
        desc.setFillColor(Theme::TextSecondary);
        desc.setPosition({x, y});
        target.draw(desc);
        y += 18.f;

        sf::Text desc2(f, "Elements are added and removed", Theme::Small);
        desc2.setFillColor(Theme::TextMuted);
        desc2.setPosition({x, y});
        target.draw(desc2);
        y += 16.f;
        
        sf::Text desc3(f, "from the same end (Top).", Theme::Small);
        desc3.setFillColor(Theme::TextMuted);
        desc3.setPosition({x, y});
        target.draw(desc3);
        y += 24.f;

        row("Push:", "O(1)");
        row("Pop:", "O(1)");
        row("Peek:", "O(1)");
        row("Search:", "O(n)");
    } else {
        row("Size:", std::to_string(m_queue.size()));
        row("Capacity:", std::to_string(m_queue.capacity()));
        row("Empty:", m_queue.isEmpty() ? "True" : "False");
        row("Front:", m_queue.isEmpty() ? "-" : std::to_string(m_queue.front()));
        row("Rear:", m_queue.isEmpty() ? "-" : std::to_string(m_queue.rear()));
        y += 10.f;
        
        sf::Text desc(f, "FIFO: First In, First Out.", Theme::Small);
        desc.setFillColor(Theme::TextSecondary);
        desc.setPosition({x, y});
        target.draw(desc);
        y += 18.f;

        sf::Text desc2(f, "Elements are added at the Rear", Theme::Small);
        desc2.setFillColor(Theme::TextMuted);
        desc2.setPosition({x, y});
        target.draw(desc2);
        y += 16.f;
        
        sf::Text desc3(f, "and removed from the Front.", Theme::Small);
        desc3.setFillColor(Theme::TextMuted);
        desc3.setPosition({x, y});
        target.draw(desc3);
        y += 24.f;

        row("Enqueue:", "O(1)");
        row("Dequeue:", "O(1)");
        row("Front/Rear:", "O(1)");
        row("Search:", "O(n)");
    }
}

void StackQueueScreen::draw(sf::RenderTarget& target) const {
    drawHeader(target);
    drawControls(target);
    
    if (m_mode == 0) {
        drawStackVisualizer(target);
    } else {
        drawQueueVisualizer(target);
    }
    
    drawInfoPanel(target);
}