#pragma once
#include "Screen.h"
#include "UITheme.h"
#include <SFML/Graphics.hpp>
#include <string>

class App;

class SettingsScreen : public Screen {
public:
    SettingsScreen(App* app, const AssetManager* assets);
    ~SettingsScreen() override;

    void onEnter() override;
    void update(float dt, sf::Vector2f mouse) override;
    void onResize(sf::Vector2u size) override;
    void draw(sf::RenderTarget& target) const override;
    bool handleEvent(const sf::Event& event, sf::Vector2f mouse) override;

private:
    void layout();
    void drawHeader(sf::RenderTarget& target) const;
    void drawSections(sf::RenderTarget& target) const;
    void drawConfirmReset(sf::RenderTarget& target) const;

    App* m_app = nullptr;

    // Header / nav
    sf::FloatRect m_backBtn{};
    bool m_backHovered = false;
    sf::FloatRect m_saveBtn{};
    bool m_saveHovered = false;

    // Section rects (built in layout)
    sf::FloatRect m_darkThemeBtn{}, m_lightThemeBtn{};
    sf::FloatRect m_accentRects[4]{};
    sf::FloatRect m_scaleRects[5]{};

    sf::FloatRect m_speedSlowBtn{}, m_speedNormBtn{}, m_speedFastBtn{};
    sf::FloatRect m_autoPlayToggle{}, m_animEffectsToggle{};

    sf::FloatRect m_sizeMinusBtn{}, m_sizePlusBtn{};
    sf::FloatRect m_graphMinusBtn{}, m_graphPlusBtn{};
    sf::FloatRect m_showStatsToggle{}, m_showComplexToggle{}, m_showPseudoToggle{};

    sf::FloatRect m_confirmClearToggle{}, m_startMaxToggle{}, m_rememberWinToggle{};
    sf::FloatRect m_resetBtn{};
    bool m_resetHovered = false;

    // Confirm dialog
    bool m_confirmResetOpen = false;
    sf::FloatRect m_confirmYesBtn{}, m_confirmNoBtn{};

    // Cached layout metrics
    float m_contentTop = 0.f;
    float m_colWidth   = 0.f;

    // Feedback
    std::string m_statusMsg;
    float       m_statusTimer = 0.f;
};