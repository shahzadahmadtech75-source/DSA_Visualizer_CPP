#include "Button.h"
#include "UITheme.h"

Button::Button(const sf::Font& font, const std::string& label)
    : m_font(&font), m_label(label) {}

void Button::setLabel(const std::string& label) { m_label = label; }
void Button::setPosition(sf::Vector2f pos)    { m_pos  = pos; }
void Button::setSize(sf::Vector2f size)       { m_size = size; }

bool Button::handleClick(sf::Vector2f mouse) {
    if (getBounds().contains(mouse)) {
        if (m_onClick) m_onClick();
        return true;
    }
    return false;
}

void Button::draw(sf::RenderTarget& target) const {
    sf::RectangleShape bg(m_size);
    bg.setPosition(m_pos);

    sf::Color fill, outline;
    switch (m_style) {
        case Style::Primary:
            fill    = m_hovered ? sf::Color(Theme::Accent.r + 20, Theme::Accent.g + 20, Theme::Accent.b) : Theme::Accent;
            outline = sf::Color::Transparent;
            break;
        case Style::Nav:
            fill    = m_active ? Theme::AccentSoft
                               : (m_hovered ? sf::Color(Theme::CardHover) : sf::Color::Transparent);
            outline = sf::Color::Transparent;
            break;
        case Style::Ghost:
        default:
            fill    = m_hovered ? Theme::CardHover : Theme::CardBg;
            outline = Theme::Border;
            break;
    }

    bg.setFillColor(fill);
    if (outline.a != 0) {
        bg.setOutlineColor(outline);
        bg.setOutlineThickness(1.f);
    }
    target.draw(bg);

    // Active indicator bar on the left (for Nav)
    if (m_style == Style::Nav && m_active) {
        sf::RectangleShape bar({3.f, m_size.y - 12.f});
        bar.setPosition({m_pos.x, m_pos.y + 6.f});
        bar.setFillColor(Theme::Accent);
        target.draw(bar);
    }

    if (!m_font || m_label.empty()) return;

    sf::Color textColor = Theme::TextPrimary;
    if (m_style == Style::Nav && !m_active && !m_hovered)
        textColor = Theme::TextSecondary;

    sf::Text text(*m_font, m_label, Theme::Body);
    text.setFillColor(textColor);
    auto b = text.getLocalBounds();
    float tx = m_pos.x + (m_size.x - b.size.x) * 0.5f - b.position.x;
    float ty = m_pos.y + (m_size.y - b.size.y) * 0.5f - b.position.y;
    if (m_style == Style::Nav) {
        tx = m_pos.x + 20.f;
    }
    text.setPosition({tx, ty});
    target.draw(text);
}