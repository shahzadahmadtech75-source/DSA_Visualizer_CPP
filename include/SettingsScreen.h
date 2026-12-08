#pragma once
#include "Screen.h"
#include "UITheme.h"
#include <SFML/Graphics.hpp>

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
    void drawContent(sf::RenderTarget& target) const;
    void drawToggle(sf::RenderTarget& target, const sf::Font& f, sf::FloatRect rect, bool state, const std::string& label) const;
    void drawDropdown(sf::RenderTarget& target, const sf::Font& f, sf::FloatRect rect, const std::string& text) const;

    App* m_app = nullptr;
    
    // UI state
    sf::FloatRect m_backBtn{};
    sf::FloatRect m_saveBtn{};
    sf::FloatRect m_resetBtn{};
    bool m_backHovered = false;
    bool m_saveHovered = false;
    bool m_resetHovered = false;

    // Interactive rects
    sf::FloatRect m_darkThemeBtn{}, m_lightThemeBtn{};
    sf::FloatRect m_accentRects[4]{};
    sf::FloatRect m_scaleRects[5]{};
    
    sf::FloatRect m_speedSlowBtn{}, m_speedNormBtn{}, m_speedFastBtn{};
    sf::FloatRect m_autoplayToggle{};
    
    sf::FloatRect m_sizeMinusBtn{}, m_sizePlusBtn{};
    sf::FloatRect m_graphSizeMinusBtn{}, m_graphSizePlusBtn{};
    sf::FloatRect m_showStatsToggle{};
    
    sf::FloatRect m_confirmClearToggle{};
    sf::FloatRect m_startMaxToggle{};
};