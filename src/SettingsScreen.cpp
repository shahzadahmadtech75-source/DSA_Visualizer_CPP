#include "SettingsScreen.h"
#include "SettingsManager.h"
#include "App.h"
#include <sstream>

SettingsScreen::SettingsScreen(App* app, const AssetManager* assets) : m_app(app) {
    m_assets = assets;
}

SettingsScreen::~SettingsScreen() = default;

void SettingsScreen::onEnter() { layout(); }

void SettingsScreen::onResize(sf::Vector2u size) {
    m_viewport = size;
    layout();
}

void SettingsScreen::layout() {
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 24.f;
    const float W = static_cast<float>(m_viewport.x);

    m_backBtn = {{side + pad, 20.f}, {96.f, 32.f}};
    m_saveBtn = {{W - pad - 100.f, 20.f}, {100.f, 32.f}};
    m_resetBtn = {{W - pad - 210.f, 20.f}, {100.f, 32.f}};

    // Rects for interactable controls
    // (These are laid out in a grid format, but simplified for the example)
    m_darkThemeBtn = {{side + pad, 120.f}, {100.f, 30.f}};
    m_lightThemeBtn = {{side + pad + 110.f, 120.f}, {100.f, 30.f}};

    for (int i = 0; i < 4; ++i) {
        m_accentRects[i] = {{side + pad + i * 40.f, 200.f}, {30.f, 30.f}};
    }

    for (int i = 0; i < 5; ++i) {
        m_scaleRects[i] = {{side + pad + i * 60.f, 280.f}, {50.f, 30.f}};
    }

    m_speedSlowBtn = {{side + pad, 380.f}, {80.f, 30.f}};
    m_speedNormBtn = {{side + pad + 90.f, 380.f}, {80.f, 30.f}};
    m_speedFastBtn = {{side + pad + 180.f, 380.f}, {80.f, 30.f}};
    m_autoplayToggle = {{side + pad, 440.f}, {50.f, 24.f}};

    m_sizeMinusBtn = {{side + pad, 540.f}, {30.f, 30.f}};
    m_sizePlusBtn  = {{side + pad + 80.f, 540.f}, {30.f, 30.f}};
    m_graphSizeMinusBtn = {{side + pad, 600.f}, {30.f, 30.f}};
    m_graphSizePlusBtn  = {{side + pad + 80.f, 600.f}, {30.f, 30.f}};
    m_showStatsToggle   = {{side + pad, 660.f}, {50.f, 24.f}};

    m_confirmClearToggle = {{side + pad, 760.f}, {50.f, 24.f}};
    m_startMaxToggle     = {{side + pad, 820.f}, {50.f, 24.f}};
}

bool SettingsScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse) {
    if (const auto* mb = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mb->button == sf::Mouse::Button::Left) {
            auto& S = SettingsManager::getInstance();

            if (m_backBtn.contains(mouse)) { if (m_app) m_app->navigateTo(Section::Home); return true; }
            if (m_saveBtn.contains(mouse)) { S.save(); return true; }
            if (m_resetBtn.contains(mouse)) { S.resetToDefaults(); S.applyTheme(); return true; }

            // Appearance
            if (m_darkThemeBtn.contains(mouse))  { S.darkTheme = true; S.applyTheme(); return true; }
            if (m_lightThemeBtn.contains(mouse)) { S.darkTheme = false; S.applyTheme(); return true; }

            for (int i = 0; i < 4; ++i) {
                if (m_accentRects[i].contains(mouse)) { S.accentColorIdx = i; S.applyTheme(); return true; }
            }

            for (int i = 0; i < 5; ++i) {
                if (m_scaleRects[i].contains(mouse)) { S.uiScale = i; return true; }
            }

            // Animation
            if (m_speedSlowBtn.contains(mouse)) { S.defaultSpeed = 15.f; return true; }
            if (m_speedNormBtn.contains(mouse)) { S.defaultSpeed = 40.f; return true; }
            if (m_speedFastBtn.contains(mouse)) { S.defaultSpeed = 80.f; return true; }
            if (m_autoplayToggle.contains(mouse)) { S.autoPlay = !S.autoPlay; return true; }

            // Viz
            if (m_sizeMinusBtn.contains(mouse)) { S.defaultArraySize = std::max(10, S.defaultArraySize - 5); return true; }
            if (m_sizePlusBtn.contains(mouse))  { S.defaultArraySize = std::min(100, S.defaultArraySize + 5); return true; }
            if (m_graphSizeMinusBtn.contains(mouse)) { S.defaultGraphSize = std::max(3, S.defaultGraphSize - 1); return true; }
            if (m_graphSizePlusBtn.contains(mouse))  { S.defaultGraphSize = std::min(15, S.defaultGraphSize + 1); return true; }
            if (m_showStatsToggle.contains(mouse))   { S.showStatistics = !S.showStatistics; return true; }

            // App
            if (m_confirmClearToggle.contains(mouse)) { S.confirmClear = !S.confirmClear; return true; }
            if (m_startMaxToggle.contains(mouse))     { S.startMaximized = !S.startMaximized; return true; }
        }
    }

    if (const auto* kp = event.getIf<sf::Event::KeyPressed>()){
        if (kp->code == sf::Keyboard::Key::Escape) {
            if (m_app) m_app->navigateTo(Section::Home);
            return true;
        }
    }
    return false;
}

void SettingsScreen::update(float dt, sf::Vector2f mouse) {
    m_backHovered = m_backBtn.contains(mouse);
    m_saveHovered = m_saveBtn.contains(mouse);
    m_resetHovered = m_resetBtn.contains(mouse);
}

void SettingsScreen::drawHeader(sf::RenderTarget& target) const {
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

    sf::Text title(f, "Settings", Theme::Section);
    title.setFillColor(Theme::TextPrimary);
    title.setStyle(sf::Text::Bold);
    title.setPosition({side + 28.f, 24.f});
    target.draw(title);

    // Save & Reset Buttons
    auto drawBtn = [&](const sf::FloatRect& r, const std::string& label, bool hovered, bool primary) {
        sf::RectangleShape bg({r.size.x, r.size.y});
        bg.setPosition(r.position);
        bg.setFillColor(primary ? Theme::Accent : Theme::CardBg);
        bg.setOutlineColor(primary ? Theme::Accent : Theme::Border);
        bg.setOutlineThickness(1.f);
        target.draw(bg);
        sf::Text t(f, label, Theme::Small);
        t.setFillColor(primary ? sf::Color::White : Theme::TextPrimary);
        auto b = t.getLocalBounds();
        t.setPosition({r.position.x + (r.size.x - b.size.x)*0.5f - b.position.x, r.position.y + (r.size.y - b.size.y)*0.5f - b.position.y});
        target.draw(t);
    };

    drawBtn(m_backBtn, "< Back", m_backHovered, false);
    drawBtn(m_resetBtn, "Reset", m_resetHovered, false);
    drawBtn(m_saveBtn, "Save", m_saveHovered, true);
}

void SettingsScreen::drawToggle(sf::RenderTarget& target, const sf::Font& f, sf::FloatRect rect, bool state, const std::string& label) const {
    sf::Text lbl(f, label, Theme::Body);
    lbl.setFillColor(Theme::TextPrimary);
    lbl.setPosition({rect.position.x + 60.f, rect.position.y + 2.f});
    target.draw(lbl);

    sf::RectangleShape bg({rect.size.x, rect.size.y});
    bg.setPosition(rect.position);
    bg.setFillColor(state ? Theme::Accent : Theme::BorderStrong);
    bg.setOutlineColor(Theme::Border);
    bg.setOutlineThickness(1.f);
    target.draw(bg);

    sf::CircleShape knob(rect.size.y * 0.4f);
    knob.setOrigin({rect.size.y * 0.4f, rect.size.y * 0.4f});
    knob.setPosition({rect.position.x + (state ? rect.size.x - rect.size.y*0.5f : rect.size.y*0.5f), rect.position.y + rect.size.y*0.5f});
    knob.setFillColor(sf::Color::White);
    target.draw(knob);
}

void SettingsScreen::drawContent(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();
    auto& S = SettingsManager::getInstance();
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 24.f;

    // --- Section: Appearance ---
    sf::Text h1(f, "Appearance", Theme::Section);
    h1.setFillColor(Theme::Accent);
    h1.setPosition({side + pad, 90.f});
    target.draw(h1);

    auto drawBtn = [&](const sf::FloatRect& r, const std::string& label, bool active) {
        sf::RectangleShape bg({r.size.x, r.size.y});
        bg.setPosition(r.position);
        bg.setFillColor(active ? Theme::AccentSoft : Theme::CardBg);
        bg.setOutlineColor(active ? Theme::Accent : Theme::Border);
        bg.setOutlineThickness(1.f);
        target.draw(bg);
        sf::Text t(f, label, Theme::Small);
        t.setFillColor(active ? Theme::Accent : Theme::TextPrimary);
        auto b = t.getLocalBounds();
        t.setPosition({r.position.x + (r.size.x - b.size.x)*0.5f - b.position.x, r.position.y + (r.size.y - b.size.y)*0.5f - b.position.y});
        target.draw(t);
    };

    drawBtn(m_darkThemeBtn, "Dark Theme", S.darkTheme);
    drawBtn(m_lightThemeBtn, "Light Theme", !S.darkTheme);

    sf::Text lblAccent(f, "Accent Color:", Theme::Body);
    lblAccent.setFillColor(Theme::TextSecondary);
    lblAccent.setPosition({side + pad, 175.f});
    target.draw(lblAccent);
    
    sf::Color presets[] = { sf::Color(86, 156, 255), sf::Color(120, 220, 160), sf::Color(180, 140, 255), sf::Color(255, 100, 120) };
    for (int i = 0; i < 4; ++i) {
        sf::CircleShape c(12.f);
        c.setOrigin({12.f, 12.f});
        c.setPosition({m_accentRects[i].position.x + 15.f, m_accentRects[i].position.y + 15.f});
        c.setFillColor(presets[i]);
        target.draw(c);
        if (S.accentColorIdx == i) {
            c.setOutlineColor(sf::Color::White);
            c.setOutlineThickness(2.f);
            target.draw(c);
        }
    }

    sf::Text lblScale(f, "UI Scaling:", Theme::Body);
    lblScale.setFillColor(Theme::TextSecondary);
    lblScale.setPosition({side + pad, 255.f});
    target.draw(lblScale);

    const char* scales[] = {"80%", "90%", "100%", "110%", "120%"};
    for (int i = 0; i < 5; ++i) {
        drawBtn(m_scaleRects[i], scales[i], S.uiScale == i);
    }

    // --- Section: Animation ---
    sf::Text h2(f, "Animation", Theme::Section);
    h2.setFillColor(Theme::Accent);
    h2.setPosition({side + pad, 350.f});
    target.draw(h2);

    drawBtn(m_speedSlowBtn, "Slow", S.defaultSpeed == 15.f);
    drawBtn(m_speedNormBtn, "Normal", S.defaultSpeed == 40.f);
    drawBtn(m_speedFastBtn, "Fast", S.defaultSpeed == 80.f);

    drawToggle(target, f, m_autoplayToggle, S.autoPlay, "Auto-Play animations by default");

    // --- Section: Visualization ---
    sf::Text h3(f, "Visualization", Theme::Section);
    h3.setFillColor(Theme::Accent);
    h3.setPosition({side + pad, 510.f});
    target.draw(h3);

    sf::Text lblSize(f, "Default Array Size:", Theme::Body);
    lblSize.setFillColor(Theme::TextSecondary);
    lblSize.setPosition({side + pad, 545.f});
    target.draw(lblSize);
    drawBtn(m_sizeMinusBtn, "-", false);
    drawBtn(m_sizePlusBtn, "+", false);
    sf::Text sizeVal(f, std::to_string(S.defaultArraySize), Theme::Body);
    sizeVal.setFillColor(Theme::TextPrimary);
    sizeVal.setPosition({side + pad + 40.f, 545.f});
    target.draw(sizeVal);

    sf::Text lblGSize(f, "Default Graph Nodes:", Theme::Body);
    lblGSize.setFillColor(Theme::TextSecondary);
    lblGSize.setPosition({side + pad, 605.f});
    target.draw(lblGSize);
    drawBtn(m_graphSizeMinusBtn, "-", false);
    drawBtn(m_graphSizePlusBtn, "+", false);
    sf::Text gSizeVal(f, std::to_string(S.defaultGraphSize), Theme::Body);
    gSizeVal.setFillColor(Theme::TextPrimary);
    gSizeVal.setPosition({side + pad + 40.f, 605.f});
    target.draw(gSizeVal);

    drawToggle(target, f, m_showStatsToggle, S.showStatistics, "Show Statistics Panels");

    // --- Section: Application ---
    sf::Text h4(f, "Application", Theme::Section);
    h4.setFillColor(Theme::Accent);
    h4.setPosition({side + pad, 730.f});
    target.draw(h4);

    drawToggle(target, f, m_confirmClearToggle, S.confirmClear, "Confirm before clearing data");
    drawToggle(target, f, m_startMaxToggle, S.startMaximized, "Start maximized");
}

void SettingsScreen::draw(sf::RenderTarget& target) const {
    drawHeader(target);
    drawContent(target);
}