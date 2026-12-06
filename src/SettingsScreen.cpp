#include "SettingsScreen.h"
#include "App.h"
#include "UITheme.h"

SettingsScreen::SettingsScreen(App* app, const AssetManager* assets) {
    m_app = app;
    m_assets = assets;
}

void SettingsScreen::onEnter() {
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    m_backBtn = {{side + 28.f, 22.f}, {96.f, 32.f}};
}

void SettingsScreen::update(float dt, sf::Vector2f mouse) {
    (void)dt;
    m_backHovered = m_backBtn.contains(mouse);
}

bool SettingsScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse) {
    if (const auto* mb = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mb->button == sf::Mouse::Button::Left && m_backBtn.contains(mouse)) {
            if (m_app) m_app->navigateTo(Section::Home);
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

void SettingsScreen::draw(sf::RenderTarget& target) const {
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;

    // Header
    sf::RectangleShape header({static_cast<float>(m_viewport.x) - side, Theme::HeaderHeight});
    header.setPosition({side, 0.f});
    header.setFillColor(Theme::HeaderBg);
    target.draw(header);

    sf::RectangleShape line({static_cast<float>(m_viewport.x) - side, 1.f});
    line.setPosition({side, Theme::HeaderHeight - 1.f});
    line.setFillColor(Theme::Border);
    target.draw(line);

    // Back button
    sf::RectangleShape backBg({m_backBtn.size.x, m_backBtn.size.y});
    backBg.setPosition(m_backBtn.position);
    backBg.setFillColor(m_backHovered ? Theme::CardHover : Theme::CardBg);
    backBg.setOutlineColor(Theme::Border);
    backBg.setOutlineThickness(1.f);
    target.draw(backBg);

    if (!m_assets) return;
    const sf::Font& f = m_assets->font();

    sf::Text backTxt(f, "< Back", Theme::Small);
    backTxt.setFillColor(m_backHovered ? Theme::Accent : Theme::TextSecondary);
    auto bb = backTxt.getLocalBounds();
    backTxt.setPosition({
        m_backBtn.position.x + (m_backBtn.size.x - bb.size.x) * 0.5f - bb.position.x,
        m_backBtn.position.y + (m_backBtn.size.y - bb.size.y) * 0.5f - bb.position.y
    });
    target.draw(backTxt);

    sf::Text title(f, "Settings", Theme::Section);
    title.setFillColor(Theme::TextPrimary);
    title.setStyle(sf::Text::Bold);
    title.setPosition({side + 28.f, 24.f});
    target.draw(title);

    // Card
    sf::FloatRect card{{side + 28.f, Theme::HeaderHeight + 36.f},
                       {std::min(620.f, static_cast<float>(m_viewport.x) - side - 56.f), 260.f}};
    sf::RectangleShape cardBg({card.size.x, card.size.y});
    cardBg.setPosition(card.position);
    cardBg.setFillColor(Theme::CardBg);
    cardBg.setOutlineColor(Theme::Border);
    cardBg.setOutlineThickness(1.f);
    target.draw(cardBg);

    float x = card.position.x + 20.f;
    float y = card.position.y + 20.f;

    sf::Text h(f, "Application", Theme::Body);
    h.setFillColor(Theme::TextMuted);
    h.setPosition({x, y});
    target.draw(h);

    y += 28.f;
    sf::Text v(f, "AlgoVision  -  v0.1.0", Theme::Body);
    v.setFillColor(Theme::TextPrimary);
    v.setPosition({x, y});
    target.draw(v);

    y += 24.f;
    sf::Text p(f, "Phase 1: Application foundation", Theme::Small);
    p.setFillColor(Theme::TextSecondary);
    p.setPosition({x, y});
    target.draw(p);

    y += 40.f;
    sf::Text coming(f, "Settings controls will be added in a future phase.", Theme::Body);
    coming.setFillColor(Theme::TextSecondary);
    coming.setPosition({x, y});
    target.draw(coming);

    y += 26.f;
    sf::Text coming2(f, "Theme, layout and data-source options are planned.", Theme::Small);
    coming2.setFillColor(Theme::TextMuted);
    coming2.setPosition({x, y});
    target.draw(coming2);
}

void SettingsScreen::onResize(sf::Vector2u size) {
    m_viewport = size;
    onEnter();
}