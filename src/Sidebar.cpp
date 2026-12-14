#include "Sidebar.h"
#include "SettingsManager.h"
#include <algorithm>
#include "App.h"
#include "UITheme.h"

namespace {
    const std::array<const char*, 8> kLabels = {
        "Home", "Sorting", "Searching", "Stack & Queue",
        "Linked List", "Binary Search Tree", "Graph Algorithms", "Settings"
    };
}

Sidebar::Sidebar() = default;

void Sidebar::init(const sf::Font& font, App* app) {
    m_font = &font;
    m_app = app;

    m_buttons.clear();
    m_buttons.reserve(kLabels.size());
    for (size_t i = 0; i < kLabels.size(); ++i) {
        Button b(font, kLabels[i]);
        b.setStyle(Button::Style::Nav);
        int id = static_cast<int>(i);
        b.setOnClick([this, id]() {
            if (m_app) m_app->navigateTo(static_cast<Section>(id));
        });
        m_buttons.push_back(std::move(b));
    }
}

void Sidebar::layout(sf::Vector2u size) {
    m_viewport = size;
    float scale = SettingsManager::getInstance().getScaleFactor();
    float baseWidth = 232.f * scale;

    // Shrink if window is narrow
    m_width = (size.x < 900) ? std::max(160.f, baseWidth * 0.85f) : baseWidth;

    const float startY = 140.f * scale;
    const float itemH = 44.f * scale;
    const float gap   = 4.f * scale;
    for (size_t i = 0; i < m_buttons.size(); ++i) {
        float y = startY + static_cast<float>(i) * (itemH + gap);
        m_buttons[i].setPosition({0.f, y});
        m_buttons[i].setSize({m_width, itemH});
    }
}
void Sidebar::setActive(int sectionId) {
    m_activeId = sectionId;
    for (size_t i = 0; i < m_buttons.size(); ++i)
        m_buttons[i].setActive(static_cast<int>(i) == sectionId);
}

void Sidebar::update(sf::Vector2f mouse) {
    for (auto& b : m_buttons) {
        bool h = b.getBounds().contains(mouse);
        b.setHovered(h);
    }
}

bool Sidebar::handleEvent(const sf::Event& event, sf::Vector2f mouse) {
    // SFML 3: use event.is / getIf for typed access.
    if (const auto* mb = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mb->button == sf::Mouse::Button::Left) {
            for (auto& b : m_buttons) {
                if (b.handleClick(mouse)) return true;
            }
        }
    }
    return false;
}

void Sidebar::draw(sf::RenderTarget& target) const {
    // Sidebar background
    sf::RectangleShape bg({m_width, static_cast<float>(m_viewport.y)});
    bg.setFillColor(Theme::SidebarBg);
    target.draw(bg);

    // Right border
    sf::RectangleShape border({1.f, static_cast<float>(m_viewport.y)});
    border.setPosition({m_width, 0.f});
    border.setFillColor(Theme::Border);
    target.draw(border);

    // Brand block
    if (m_font) {
        // Accent dot
        sf::CircleShape dot(6.f);
        dot.setPosition({22.f, 32.f});
        dot.setFillColor(Theme::Accent);
        target.draw(dot);

        sf::Text brand(*m_font, "AlgoVision", 22);
        brand.setFillColor(Theme::TextPrimary);
        brand.setStyle(sf::Text::Bold);
        brand.setPosition({38.f, 24.f});
        target.draw(brand);

        sf::Text sub(*m_font, "DSA Visualizer", Theme::Small);
        sub.setFillColor(Theme::TextMuted);
        sub.setPosition({40.f, 56.f});
        target.draw(sub);
    }

    // Nav section label
    if (m_font) {
        sf::Text label(*m_font, "NAVIGATION", 10);
        label.setFillColor(Theme::TextMuted);
        label.setPosition({22.f, 116.f});
        target.draw(label);
    }

    for (const auto& b : m_buttons) b.draw(target);

    // Version footer
    if (m_font) {
        sf::Text v(*m_font, "v0.1.0  -  Phase 1", Theme::Small);
        v.setFillColor(Theme::TextMuted);
        v.setPosition({22.f, static_cast<float>(m_viewport.y) - 34.f});
        target.draw(v);
    }
}