#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <functional>
#include <string>
#include <vector>

#include "Button.h"
#include "UITheme.h"

class AssetManager;
class App;

// Sidebar with brand block + nav items.
class Sidebar {
public:
    struct Item {
        std::string label;
        int         sectionId = 0;
    };

    Sidebar();

    void init(const sf::Font& font, App* app);
    void layout(sf::Vector2u windowSize);
    void update(sf::Vector2f mouse);
    bool handleEvent(const sf::Event& event, sf::Vector2f mouse);
    void draw(sf::RenderTarget& target) const;

    void setActive(int sectionId);

    float width() const { return m_width; }

private:
    float m_width = Theme::SidebarWidth;
    std::vector<Button> m_buttons;
    const sf::Font* m_font = nullptr;
    App* m_app = nullptr;
    int m_activeId = 0;
    sf::Vector2u m_viewport{1280, 800};
};