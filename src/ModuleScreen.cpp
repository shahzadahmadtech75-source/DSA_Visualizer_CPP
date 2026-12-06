#include "ModuleScreen.h"
#include "App.h"
#include "UITheme.h"
#include <sstream>

ModuleScreen::ModuleScreen(App* app,
                           const AssetManager* assets,
                           std::string title,
                           std::string description,
                           Section section)
    : m_app(app),
      m_title(std::move(title)),
      m_description(std::move(description)),
      m_section(section) {
    m_assets = assets;
}

void ModuleScreen::onEnter() { layout(); }

void ModuleScreen::layout() {
    const float side  = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad   = 28.f;
    const float top   = Theme::HeaderHeight + 96.f;
    const float availW = static_cast<float>(m_viewport.x) - side - pad * 2.f;
    const float availH = static_cast<float>(m_viewport.y) - top - pad;

    // Back button (top-left of content area)
    m_backBtn = {{side + pad, 22.f}, {96.f, 32.f}};

    // Two-column: 65% viz, 35% info. Stack vertically under 800px width.
    if (availW < 780.f) {
        float vizH = availH * 0.60f;
        m_vizPanel  = {{side + pad, top}, {availW, vizH}};
        m_infoPanel = {{side + pad, top + vizH + 16.f}, {availW, availH - vizH - 16.f}};
    } else {
        float vizW = availW * 0.65f - 12.f;
        float infoW = availW - vizW - 24.f;
        m_vizPanel  = {{side + pad, top}, {vizW, availH}};
        m_infoPanel = {{side + pad + vizW + 24.f, top}, {infoW, availH}};
    }
}

void ModuleScreen::update(float dt, sf::Vector2f mouse) {
    (void)dt;
    m_backHovered = m_backBtn.contains(mouse);
}

bool ModuleScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse) {
    if (const auto* mb = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mb->button == sf::Mouse::Button::Left) {
            if (m_backBtn.contains(mouse)) {
                if (m_app) m_app->navigateTo(Section::Home);
                return true;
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

void ModuleScreen::drawHeader(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;

    // Header strip
    sf::RectangleShape header({static_cast<float>(m_viewport.x) - side, Theme::HeaderHeight});
    header.setPosition({side, 0.f});
    header.setFillColor(Theme::HeaderBg);
    target.draw(header);

    sf::RectangleShape line({static_cast<float>(m_viewport.x) - side, 1.f});
    line.setPosition({side, Theme::HeaderHeight - 1.f});
    line.setFillColor(Theme::Border);
    target.draw(line);

    sf::Text title(f, m_title, Theme::Section);
    title.setFillColor(Theme::TextPrimary);
    title.setStyle(sf::Text::Bold);
    title.setPosition({side + 28.f, 24.f});
    target.draw(title);
}

void ModuleScreen::drawVisualizationPanel(sf::RenderTarget& target) const {
    sf::RectangleShape bg({m_vizPanel.size.x, m_vizPanel.size.y});
    bg.setPosition(m_vizPanel.position);
    bg.setFillColor(Theme::CardBg);
    bg.setOutlineColor(Theme::Border);
    bg.setOutlineThickness(1.f);
    target.draw(bg);

    if (!m_assets) return;
    const sf::Font& f = m_assets->font();

    sf::Text heading(f, "Visualization", Theme::Body);
    heading.setFillColor(Theme::TextMuted);
    heading.setPosition({m_vizPanel.position.x + 16.f,
                         m_vizPanel.position.y + 14.f});
    target.draw(heading);

    // Placeholder wireframe in the middle
    float cx = m_vizPanel.position.x + m_vizPanel.size.x * 0.5f;
    float cy = m_vizPanel.position.y + m_vizPanel.size.y * 0.5f;

    for (int i = 0; i < 7; ++i) {
        float w = 22.f + i * 8.f;
        float h = m_vizPanel.size.y * 0.20f + i * 6.f;
        float x = cx - (7 * 30.f) * 0.5f + i * 30.f;
        sf::RectangleShape bar({w, h});
        bar.setPosition({x, cy - h * 0.5f + 10.f});
        bar.setFillColor(Theme::AccentSoft);
        bar.setOutlineColor(Theme::Accent);
        bar.setOutlineThickness(1.f);
        target.draw(bar);
    }

    sf::Text msg(f, "Coming in a future phase", Theme::Body);
    msg.setFillColor(Theme::TextMuted);
    auto b = msg.getLocalBounds();
    msg.setPosition({cx - b.size.x * 0.5f,
                     m_vizPanel.position.y + m_vizPanel.size.y - 44.f});
    target.draw(msg);
}

void ModuleScreen::drawInfoPanel(sf::RenderTarget& target) const {
    sf::RectangleShape bg({m_infoPanel.size.x, m_infoPanel.size.y});
    bg.setPosition(m_infoPanel.position);
    bg.setFillColor(Theme::CardBg);
    bg.setOutlineColor(Theme::Border);
    bg.setOutlineThickness(1.f);
    target.draw(bg);

    if (!m_assets) return;
    const sf::Font& f = m_assets->font();

    float x = m_infoPanel.position.x + 16.f;
    float y = m_infoPanel.position.y + 16.f;

    sf::Text heading(f, "About this module", Theme::Body);
    heading.setFillColor(Theme::TextMuted);
    heading.setPosition({x, y});
    target.draw(heading);

    y += 32.f;
    sf::Text desc(f, m_description, Theme::Body);
    desc.setFillColor(Theme::TextSecondary);

    // Simple word wrap
    std::string word, line;
    std::istringstream iss(m_description);
    const float maxW = m_infoPanel.size.x - 32.f;
    while (iss >> word) {
        std::string test = line.empty() ? word : line + " " + word;
        sf::Text probe(f, test, Theme::Body);
        if (probe.getLocalBounds().size.x > maxW && !line.empty()) {
            sf::Text t(f, line, Theme::Body);
            t.setFillColor(Theme::TextSecondary);
            t.setPosition({x, y});
            target.draw(t);
            y += 22.f;
            line = word;
        } else {
            line = test;
        }
    }
    if (!line.empty()) {
        sf::Text t(f, line, Theme::Body);
        t.setFillColor(Theme::TextSecondary);
        t.setPosition({x, y});
        target.draw(t);
        y += 22.f;
    }

    y += 12.f;
    sf::Text status(f, "Status: Placeholder", Theme::Small);
    status.setFillColor(sf::Color(255, 181, 110));
    status.setPosition({x, y});
    target.draw(status);

    y += 28.f;
    sf::Text hint(f, "The visualizer for this module will", Theme::Small);
    hint.setFillColor(Theme::TextMuted);
    hint.setPosition({x, y});
    target.draw(hint);

    sf::Text hint2(f, "be implemented in Phase 2.", Theme::Small);
    hint2.setFillColor(Theme::TextMuted);
    hint2.setPosition({x, y + 18.f});
    target.draw(hint2);
}

void ModuleScreen::draw(sf::RenderTarget& target) const {
    drawHeader(target);

    // Back button
    sf::RectangleShape backBg({m_backBtn.size.x, m_backBtn.size.y});
    backBg.setPosition(m_backBtn.position);
    backBg.setFillColor(m_backHovered ? Theme::CardHover : Theme::CardBg);
    backBg.setOutlineColor(Theme::Border);
    backBg.setOutlineThickness(1.f);
    target.draw(backBg);

    if (m_assets) {
        const sf::Font& f = m_assets->font();
        sf::Text backTxt(f, "< Back", Theme::Small);
        backTxt.setFillColor(m_backHovered ? Theme::Accent : Theme::TextSecondary);
        auto b = backTxt.getLocalBounds();
        backTxt.setPosition({
            m_backBtn.position.x + (m_backBtn.size.x - b.size.x) * 0.5f - b.position.x,
            m_backBtn.position.y + (m_backBtn.size.y - b.size.y) * 0.5f - b.position.y
        });
        target.draw(backTxt);

        // Module description subtitle under the header title
        sf::Text sub(f, m_description, Theme::Small);
        sub.setFillColor(Theme::TextSecondary);
        sub.setPosition({m_app ? m_app->sidebarWidth() + 28.f : Theme::SidebarWidth + 28.f,
                         Theme::HeaderHeight + 36.f});
        target.draw(sub);
    }

    drawVisualizationPanel(target);
    drawInfoPanel(target);
}

void ModuleScreen::onResize(sf::Vector2u size) {
    m_viewport = size;
    layout();
}