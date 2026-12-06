#pragma once
#include <SFML/Graphics.hpp>
#include <functional>
#include <string>
#include "UITheme.h"
// Dashboard module card. Draws title, description, identifier and
// reacts to hover / click.
class Card {
public:
    Card() = default;
    Card(const sf::Font& font,
         std::string title,
         std::string description,
         std::string identifier,   // small glyph/label
         sf::Color accent);

    void setBounds(sf::FloatRect b) { m_bounds = b; }
    sf::FloatRect getBounds() const { return m_bounds; }

    void setHovered(bool h) { m_hovered = h; }
    bool isHovered() const { return m_hovered; }

    void setOnOpen(std::function<void()> cb) { m_onOpen = std::move(cb); }
    bool handleClick(sf::Vector2f mouse);

    void draw(sf::RenderTarget& target) const;

    const std::string& title() const { return m_title; }

private:
    const sf::Font* m_font = nullptr;
    std::string m_title;
    std::string m_description;
    std::string m_identifier;
    sf::Color   m_accent = Theme::Accent;

    sf::FloatRect m_bounds{};
    bool m_hovered = false;
    std::function<void()> m_onOpen;

    void drawIdentifier(sf::RenderTarget& target, sf::Vector2f at) const;
};

// Avoid forward-decl dependency: include theme at bottom
