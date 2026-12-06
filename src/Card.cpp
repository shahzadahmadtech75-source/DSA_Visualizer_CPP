#include "Card.h"
#include "UITheme.h"
#include <sstream>
#include <vector>

Card::Card(const sf::Font& font,
           std::string title,
           std::string description,
           std::string identifier,
           sf::Color accent)
    : m_font(&font),
      m_title(std::move(title)),
      m_description(std::move(description)),
      m_identifier(std::move(identifier)),
      m_accent(accent) {}

bool Card::handleClick(sf::Vector2f mouse) {
    if (m_bounds.contains(mouse)) {
        if (m_onOpen) m_onOpen();
        return true;
    }
    return false;
}

void Card::drawIdentifier(sf::RenderTarget& target, sf::Vector2f at) const {
    // Simple geometric identifier: a rounded square with the accent colour
    // plus the first letter / symbol drawn inside.
    sf::RectangleShape box({40.f, 40.f});
    box.setPosition(at);
    box.setFillColor(sf::Color(m_accent.r, m_accent.g, m_accent.b, 45));
    box.setOutlineColor(m_accent);
    box.setOutlineThickness(1.5f);
    target.draw(box);

    if (!m_font) return;
    sf::Text glyph(*m_font, m_identifier, 18);
    glyph.setFillColor(m_accent);
    auto gb = glyph.getLocalBounds();
    glyph.setPosition({
        at.x + (40.f - gb.size.x) * 0.5f - gb.position.x,
        at.y + (40.f - gb.size.y) * 0.5f - gb.position.y - 1.f
    });
    target.draw(glyph);
}

void Card::draw(sf::RenderTarget& target) const {
    sf::RectangleShape bg({m_bounds.size.x, m_bounds.size.y});
    bg.setPosition(m_bounds.position);
    bg.setFillColor(m_hovered ? Theme::CardHover : Theme::CardBg);
    bg.setOutlineColor(m_hovered ? Theme::Accent : Theme::Border);
    bg.setOutlineThickness(1.f);
    target.draw(bg);

    // Accent top bar
    sf::RectangleShape bar({m_bounds.size.x - 2.f, 3.f});
    bar.setPosition({m_bounds.position.x + 1.f, m_bounds.position.y + 1.f});
    bar.setFillColor(m_accent);
    target.draw(bar);

    if (!m_font) return;

    // Identifier box
    drawIdentifier(target, {m_bounds.position.x + Theme::CardPadding,
                            m_bounds.position.y + Theme::CardPadding + 6.f});

    // Title
    sf::Text title(*m_font, m_title, Theme::CardTitle);
    title.setFillColor(Theme::TextPrimary);
    title.setStyle(sf::Text::Bold);
    title.setPosition({
        m_bounds.position.x + Theme::CardPadding,
        m_bounds.position.y + Theme::CardPadding + 62.f
    });
    target.draw(title);

    // Description — simple wrap
    sf::Text desc(*m_font, "", Theme::Small);
    desc.setFillColor(Theme::TextSecondary);
    desc.setPosition({
        m_bounds.position.x + Theme::CardPadding,
        m_bounds.position.y + Theme::CardPadding + 92.f
    });

    const float maxWidth = m_bounds.size.x - Theme::CardPadding * 2.f;
    std::string line, word, out;
    std::istringstream iss(m_description);
    std::vector<std::string> lines;
    while (iss >> word) {
        std::string test = line.empty() ? word : line + " " + word;
        sf::Text probe(*m_font, test, Theme::Small);
        if (probe.getLocalBounds().size.x > maxWidth && !line.empty()) {
            lines.push_back(line);
            line = word;
        } else {
            line = test;
        }
    }
    if (!line.empty()) lines.push_back(line);
    float y = desc.getPosition().y;
    for (auto& l : lines) {
        sf::Text t(*m_font, l, Theme::Small);
        t.setFillColor(Theme::TextSecondary);
        t.setPosition({desc.getPosition().x, y});
        target.draw(t);
        y += 18.f;
    }

    // "Open →" footer
    sf::Text open(*m_font, m_hovered ? "Open  ->" : "Open", Theme::Small);
    open.setFillColor(m_hovered ? Theme::Accent : Theme::TextMuted);
    open.setPosition({
        m_bounds.position.x + Theme::CardPadding,
        m_bounds.position.y + m_bounds.size.y - 28.f
    });
    target.draw(open);
}