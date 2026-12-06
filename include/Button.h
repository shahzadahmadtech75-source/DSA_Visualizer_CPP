#pragma once
#include <SFML/Graphics.hpp>
#include <functional>
#include <string>

// Reusable clickable button with hover state.
class Button {
public:
    Button() = default;
    Button(const sf::Font& font, const std::string& label);

    void setLabel(const std::string& label);
    void setPosition(sf::Vector2f pos);
    void setSize(sf::Vector2f size);
    void setOnClick(std::function<void()> cb) { m_onClick = std::move(cb); }

    sf::Vector2f getSize() const { return m_size; }
    sf::FloatRect getBounds() const { return {m_pos, m_size}; }

    void setHovered(bool h) { m_hovered = h; }
    bool isHovered() const { return m_hovered; }

    // Returns true if click was consumed.
    bool handleClick(sf::Vector2f mouse);

    void draw(sf::RenderTarget& target) const;

    // Visual variants
    enum class Style { Primary, Ghost, Nav };
    void setStyle(Style s) { m_style = s; }

    void setActive(bool a) { m_active = a; }
    bool isActive() const { return m_active; }

private:
    const sf::Font* m_font = nullptr;
    std::string m_label;
    sf::Vector2f m_pos{0.f, 0.f};
    sf::Vector2f m_size{140.f, 40.f};
    std::function<void()> m_onClick;

    bool m_hovered = false;
    bool m_active  = false;
    Style m_style  = Style::Primary;
};