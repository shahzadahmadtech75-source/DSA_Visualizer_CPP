#include "SettingsScreen.h"
#include "SettingsManager.h"
#include "App.h"
#include <sstream>
#include <algorithm>
#include <cmath>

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
    const float pad  = 24.f;
    const float W    = static_cast<float>(m_viewport.x);

    m_backBtn = {{side + pad, 20.f}, {96.f, 32.f}};
    m_saveBtn = {{W - pad - 96.f, 20.f}, {96.f, 32.f}};

    m_contentTop = Theme::HeaderHeight + 20.f;
    const float availW = W - side - pad * 2.f;
    m_colWidth = (availW - 24.f) * 0.5f;
    const float colL = side + pad;
    const float colR = colL + m_colWidth + 24.f;

    // ── LEFT COLUMN: Appearance ─────────────────────────────────
    float y = m_contentTop + 40.f;                       // below section header
    m_darkThemeBtn  = {{colL, y}, {m_colWidth * 0.48f, 30.f}};
    m_lightThemeBtn = {{colL + m_colWidth * 0.52f, y}, {m_colWidth * 0.48f, 30.f}};
    y += 58.f;

    for (int i = 0; i < 4; ++i)
        m_accentRects[i] = {{colL + i * 44.f, y}, {32.f, 32.f}};
    y += 56.f;

    for (int i = 0; i < 5; ++i) {
        float w = (m_colWidth - 4 * 6.f) / 5.f;
        m_scaleRects[i] = {{colL + i * (w + 6.f), y}, {w, 30.f}};
    }
    y += 76.f;                                           // spacing to next section

    // ── LEFT COLUMN: Animation ──────────────────────────────────
    m_speedSlowBtn = {{colL, y}, {(m_colWidth - 12.f) / 3.f, 30.f}};
    m_speedNormBtn = {{colL + (m_colWidth - 12.f) / 3.f + 6.f, y}, {(m_colWidth - 12.f) / 3.f, 30.f}};
    m_speedFastBtn = {{colL + 2 * ((m_colWidth - 12.f) / 3.f + 6.f), y}, {(m_colWidth - 12.f) / 3.f, 30.f}};
    y += 52.f;

    m_autoPlayToggle    = {{colL, y}, {46.f, 24.f}};
    y += 52.f;                                           // toggle needs ~50px for label+sub
    m_animEffectsToggle = {{colL, y}, {46.f, 24.f}};

    // ── RIGHT COLUMN: Visualization ─────────────────────────────
    float ry = m_contentTop + 40.f;
    m_sizeMinusBtn = {{colR, ry}, {30.f, 30.f}};
    m_sizePlusBtn  = {{colR + 90.f, ry}, {30.f, 30.f}};
    ry += 50.f;

    m_graphMinusBtn = {{colR, ry}, {30.f, 30.f}};
    m_graphPlusBtn  = {{colR + 90.f, ry}, {30.f, 30.f}};
    ry += 56.f;

    m_showStatsToggle   = {{colR, ry}, {46.f, 24.f}};
    ry += 52.f;
    m_showComplexToggle = {{colR, ry}, {46.f, 24.f}};
    ry += 52.f;
    m_showPseudoToggle  = {{colR, ry}, {46.f, 24.f}};
    ry += 76.f;

    // ── RIGHT COLUMN: Application ───────────────────────────────
    m_confirmClearToggle = {{colR, ry}, {46.f, 24.f}};
    ry += 52.f;
    m_startMaxToggle     = {{colR, ry}, {46.f, 24.f}};
    ry += 52.f;
    m_rememberWinToggle  = {{colR, ry}, {46.f, 24.f}};
    ry += 64.f;
    m_resetBtn = {{colR, ry}, {160.f, 34.f}};

    // Confirm dialog
    const float cW = 420.f, cH = 160.f;
    sf::FloatRect dlg{{(W - cW) * 0.5f, (static_cast<float>(m_viewport.y) - cH) * 0.5f}, {cW, cH}};
    m_confirmYesBtn = {{dlg.position.x + 40.f, dlg.position.y + cH - 56.f}, {140.f, 34.f}};
    m_confirmNoBtn  = {{dlg.position.x + cW - 180.f, dlg.position.y + cH - 56.f}, {140.f, 34.f}};
}

void SettingsScreen::update(float dt, sf::Vector2f mouse) {
    m_backHovered  = m_backBtn.contains(mouse);
    m_saveHovered  = m_saveBtn.contains(mouse);
    m_resetHovered = m_resetBtn.contains(mouse);

    if (m_statusTimer > 0.f) {
        m_statusTimer -= dt;
        if (m_statusTimer <= 0.f) m_statusMsg.clear();
    }
}

bool SettingsScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse) {
    auto& S = SettingsManager::getInstance();

    // Confirm dialog intercepts first
    if (m_confirmResetOpen) {
        if (const auto* mb = event.getIf<sf::Event::MouseButtonPressed>()) {
            if (mb->button == sf::Mouse::Button::Left) {
                if (m_confirmYesBtn.contains(mouse)) {
                    S.resetToDefaults();
                    S.applyTheme();
                    S.save();
                    m_confirmResetOpen = false;
                    m_statusMsg = "Settings reset to defaults";
                    m_statusTimer = 2.f;
                    return true;
                }
                if (m_confirmNoBtn.contains(mouse)) {
                    m_confirmResetOpen = false;
                    return true;
                }
            }
        }
        return false;
    }

    if (const auto* mb = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mb->button == sf::Mouse::Button::Left) {
            if (m_backBtn.contains(mouse)) { if (m_app) m_app->navigateTo(Section::Home); return true; }
            if (m_saveBtn.contains(mouse)) {
                S.save();
                m_statusMsg = "Settings saved";
                m_statusTimer = 2.f;
                return true;
            }

            // Appearance
            if (m_darkThemeBtn.contains(mouse))  { S.darkTheme = true;  S.applyTheme(); return true; }
            if (m_lightThemeBtn.contains(mouse)) { S.darkTheme = false; S.applyTheme(); return true; }
            for (int i = 0; i < 4; ++i)
                if (m_accentRects[i].contains(mouse)) { S.accentColorIdx = i; S.applyTheme(); return true; }
            for (int i = 0; i < 5; ++i)
                if (m_scaleRects[i].contains(mouse))  { S.uiScale = i; return true; }

            // Animation
            if (m_speedSlowBtn.contains(mouse)) { S.defaultSpeed = 15.f; return true; }
            if (m_speedNormBtn.contains(mouse)) { S.defaultSpeed = 40.f; return true; }
            if (m_speedFastBtn.contains(mouse)) { S.defaultSpeed = 80.f; return true; }
            if (m_autoPlayToggle.contains(mouse))    { S.autoPlay = !S.autoPlay; return true; }
            if (m_animEffectsToggle.contains(mouse)) { S.animationEffects = !S.animationEffects; return true; }

            // Visualization
            if (m_sizeMinusBtn.contains(mouse)) { S.defaultArraySize = std::max(5, S.defaultArraySize - 5); return true; }
            if (m_sizePlusBtn.contains(mouse))  { S.defaultArraySize = std::min(100, S.defaultArraySize + 5); return true; }
            if (m_graphMinusBtn.contains(mouse)) { S.defaultGraphSize = std::max(3, S.defaultGraphSize - 1); return true; }
            if (m_graphPlusBtn.contains(mouse))  { S.defaultGraphSize = std::min(15, S.defaultGraphSize + 1); return true; }
            if (m_showStatsToggle.contains(mouse))   { S.showStatistics = !S.showStatistics; return true; }
            if (m_showComplexToggle.contains(mouse)) { S.showComplexity = !S.showComplexity; return true; }
            if (m_showPseudoToggle.contains(mouse))  { S.showPseudocode = !S.showPseudocode; return true; }

            // Application
            if (m_confirmClearToggle.contains(mouse)) { S.confirmClear = !S.confirmClear; return true; }
            if (m_startMaxToggle.contains(mouse))     { S.startMaximized = !S.startMaximized; return true; }
            if (m_rememberWinToggle.contains(mouse))  { S.rememberWindow = !S.rememberWindow; return true; }
            if (m_resetBtn.contains(mouse)) { m_confirmResetOpen = true; return true; }
        }
    }

    if (const auto* kp = event.getIf<sf::Event::KeyPressed>()) {
        if (kp->code == sf::Keyboard::Key::Escape) {
            if (m_confirmResetOpen) { m_confirmResetOpen = false; return true; }
            if (m_app) m_app->navigateTo(Section::Home);
            return true;
        }
    }
    return false;
}

// ─────────── Drawing helpers ───────────

static void drawButton(sf::RenderTarget& t, const sf::Font& f,
                       const sf::FloatRect& r, const std::string& label,
                       bool active, bool hovered) {
    sf::RectangleShape bg({r.size.x, r.size.y});
    bg.setPosition(r.position);
    bg.setFillColor(active ? Theme::Accent : (hovered ? Theme::CardHover : Theme::CardBg));
    bg.setOutlineColor(active ? Theme::Accent : Theme::Border);
    bg.setOutlineThickness(1.f);
    t.draw(bg);

    sf::Text txt(f, label, Theme::Small);
    txt.setFillColor(active ? sf::Color::White : Theme::TextPrimary);
    auto b = txt.getLocalBounds();
    txt.setPosition({r.position.x + (r.size.x - b.size.x) * 0.5f - b.position.x,
                     r.position.y + (r.size.y - b.size.y) * 0.5f - b.position.y - 2.f});
    t.draw(txt);
}

static void drawToggle(sf::RenderTarget& t, const sf::Font& f,
                       const sf::FloatRect& r, bool on, const std::string& label,
                       const std::string& sub) {
    sf::RectangleShape bg({r.size.x, r.size.y});
    bg.setPosition(r.position);
    bg.setFillColor(on ? Theme::Accent : Theme::BorderStrong);
    bg.setOutlineColor(Theme::Border);
    bg.setOutlineThickness(1.f);
    t.draw(bg);

    float kr = r.size.y * 0.42f;
    sf::CircleShape knob(kr);
    knob.setOrigin({kr, kr});
    knob.setPosition({r.position.x + (on ? r.size.x - r.size.y * 0.5f : r.size.y * 0.5f),
                      r.position.y + r.size.y * 0.5f});
    knob.setFillColor(sf::Color::White);
    t.draw(knob);

    sf::Text lt(f, label, Theme::Body);
    lt.setFillColor(Theme::TextPrimary);
    lt.setPosition({r.position.x + r.size.x + 12.f, r.position.y - 2.f});
    t.draw(lt);

    if (!sub.empty()) {
        sf::Text st(f, sub, Theme::Small);
        st.setFillColor(Theme::TextMuted);
        st.setPosition({r.position.x + r.size.x + 12.f, r.position.y + 18.f});
        t.draw(st);
    }
}

static void drawSectionHeader(sf::RenderTarget& t, const sf::Font& f,
                              float x, float y, const std::string& title) {
    sf::RectangleShape bar({4.f, 22.f});
    bar.setPosition({x, y});
    bar.setFillColor(Theme::Accent);
    t.draw(bar);

    sf::Text tt(f, title, 16);
    tt.setFillColor(Theme::TextPrimary);
    tt.setStyle(sf::Text::Bold);
    tt.setPosition({x + 12.f, y - 2.f});
    t.draw(tt);
}

static void drawFieldLabel(sf::RenderTarget& t, const sf::Font& f,
                           float x, float y, const std::string& s) {
    sf::Text tt(f, s, Theme::Small);
    tt.setFillColor(Theme::TextSecondary);
    tt.setPosition({x, y});
    t.draw(tt);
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

    drawButton(target, f, m_backBtn, "< Back", false, m_backHovered);
    drawButton(target, f, m_saveBtn, "Save", true, m_saveHovered);
}

void SettingsScreen::drawSections(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();
    auto& S = SettingsManager::getInstance();
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad  = 24.f;
    const float colL = side + pad;
    const float colR = colL + m_colWidth + 24.f;

    auto sectionHeader = [&](float x, float y, const std::string& title) {
        sf::RectangleShape bar({4.f, 22.f});
        bar.setPosition({x, y});
        bar.setFillColor(Theme::Accent);
        target.draw(bar);
        sf::Text t(f, title, 16);
        t.setFillColor(Theme::TextPrimary);
        t.setStyle(sf::Text::Bold);
        t.setPosition({x + 12.f, y - 2.f});
        target.draw(t);
    };
    auto fieldLabel = [&](float x, float y, const std::string& s) {
        sf::Text t(f, s, Theme::Small);
        t.setFillColor(Theme::TextSecondary);
        t.setPosition({x, y});
        target.draw(t);
    };

    // ── Appearance ──────────────────────────────────────────────
    sectionHeader(colL, m_contentTop, "Appearance");
    fieldLabel(colL, m_darkThemeBtn.position.y - 22.f, "Theme");
    drawButton(target, f, m_darkThemeBtn,  "Dark",  S.darkTheme,  false);
    drawButton(target, f, m_lightThemeBtn, "Light", !S.darkTheme, false);

    fieldLabel(colL, m_accentRects[0].position.y - 22.f, "Accent Color");
    sf::Color presets[4] = {
        sf::Color(86,156,255), sf::Color(120,220,160),
        sf::Color(180,140,255), sf::Color(255,100,120)
    };
    for (int i = 0; i < 4; ++i) {
        sf::CircleShape c(14.f);
        c.setOrigin({14.f, 14.f});
        c.setPosition({m_accentRects[i].position.x + 16.f, m_accentRects[i].position.y + 16.f});
        c.setFillColor(presets[i]);
        c.setOutlineColor(S.accentColorIdx == i ? sf::Color::White : Theme::Border);
        c.setOutlineThickness(S.accentColorIdx == i ? 3.f : 1.f);
        target.draw(c);
    }

    fieldLabel(colL, m_scaleRects[0].position.y - 22.f, "UI Scaling");
    const char* scales[5] = {"80%", "90%", "100%", "110%", "120%"};
    for (int i = 0; i < 5; ++i)
        drawButton(target, f, m_scaleRects[i], scales[i], S.uiScale == i, false);

    // ── Animation ───────────────────────────────────────────────
    sectionHeader(colL, m_speedSlowBtn.position.y - 36.f, "Animation");
    fieldLabel(colL, m_speedSlowBtn.position.y - 22.f, "Default speed preset");
    drawButton(target, f, m_speedSlowBtn, "Slow",   S.defaultSpeed == 15.f, false);
    drawButton(target, f, m_speedNormBtn, "Normal", S.defaultSpeed == 40.f, false);
    drawButton(target, f, m_speedFastBtn, "Fast",   S.defaultSpeed == 80.f, false);

    drawToggle(target, f, m_autoPlayToggle, S.autoPlay, "Auto-Play",
               "Start animations automatically");
    drawToggle(target, f, m_animEffectsToggle, S.animationEffects, "Animation effects",
               "Highlight pulses & fades");

    // ── Visualization ───────────────────────────────────────────
    sectionHeader(colR, m_contentTop, "Visualization");
    fieldLabel(colR, m_sizeMinusBtn.position.y - 22.f, "Default array size (Sorting & Searching)");
    drawButton(target, f, m_sizeMinusBtn, "-", false, false);
    drawButton(target, f, m_sizePlusBtn,  "+", false, false);
    {
        sf::Text v(f, std::to_string(S.defaultArraySize), Theme::Body);
        v.setFillColor(Theme::TextPrimary);
        v.setPosition({colR + 42.f, m_sizeMinusBtn.position.y + 2.f});
        target.draw(v);
    }

    fieldLabel(colR, m_graphMinusBtn.position.y - 22.f, "Default graph size (nodes)");
    drawButton(target, f, m_graphMinusBtn, "-", false, false);
    drawButton(target, f, m_graphPlusBtn,  "+", false, false);
    {
        sf::Text v(f, std::to_string(S.defaultGraphSize), Theme::Body);
        v.setFillColor(Theme::TextPrimary);
        v.setPosition({colR + 42.f, m_graphMinusBtn.position.y + 2.f});
        target.draw(v);
    }

    drawToggle(target, f, m_showStatsToggle, S.showStatistics, "Statistics panels",
               "Show comparison/step counters");
    drawToggle(target, f, m_showComplexToggle, S.showComplexity, "Complexity panels",
               "Show Big-O information");
    drawToggle(target, f, m_showPseudoToggle, S.showPseudocode, "Pseudocode panels",
               "Show algorithm pseudocode (hidden by default)");

    // ── Application ─────────────────────────────────────────────
    sectionHeader(colR, m_confirmClearToggle.position.y - 36.f, "Application");
    drawToggle(target, f, m_confirmClearToggle, S.confirmClear, "Confirm before clearing",
               "Ask before wiping visualizer data");
    drawToggle(target, f, m_startMaxToggle, S.startMaximized, "Start maximized",
               "Launch with maximized window");
    drawToggle(target, f, m_rememberWinToggle, S.rememberWindow, "Remember window size",
               "Restore last window geometry");

    drawButton(target, f, m_resetBtn, "Reset to Defaults", false, m_resetHovered);

    if (!m_statusMsg.empty()) {
        sf::Text sm(f, m_statusMsg, Theme::Small);
        sm.setFillColor(Theme::Accent2);
        sm.setPosition({colL, m_viewport.y - 40.f});
        target.draw(sm);
    }
}
void SettingsScreen::drawConfirmReset(sf::RenderTarget& target) const {
    if (!m_assets || !m_confirmResetOpen) return;
    const sf::Font& f = m_assets->font();

    // Dim
    sf::RectangleShape dim({static_cast<float>(m_viewport.x),
                            static_cast<float>(m_viewport.y)});
    dim.setFillColor(sf::Color(0, 0, 0, 160));
    target.draw(dim);

    const float cW = 420.f, cH = 160.f;
    const float x = (static_cast<float>(m_viewport.x) - cW) * 0.5f;
    const float y = (static_cast<float>(m_viewport.y) - cH) * 0.5f;

    sf::RectangleShape dlg({cW, cH});
    dlg.setPosition({x, y});
    dlg.setFillColor(Theme::CardBg);
    dlg.setOutlineColor(Theme::Accent);
    dlg.setOutlineThickness(2.f);
    target.draw(dlg);

    sf::Text tt(f, "Reset all settings?", Theme::Section);
    tt.setFillColor(Theme::TextPrimary);
    tt.setStyle(sf::Text::Bold);
    tt.setPosition({x + 24.f, y + 20.f});
    target.draw(tt);

    sf::Text sub(f, "Theme, scaling, animation and preferences will return to defaults.",
                 Theme::Small);
    sub.setFillColor(Theme::TextSecondary);
    sub.setPosition({x + 24.f, y + 52.f});
    target.draw(sub);

    drawButton(target, f, m_confirmYesBtn, "Reset", true, false);
    drawButton(target, f, m_confirmNoBtn,  "Cancel", false, false);
}

void SettingsScreen::draw(sf::RenderTarget& target) const {
    drawHeader(target);
    drawSections(target);
    drawConfirmReset(target);
}