#pragma once
#include "Screen.h"

class App;

class SettingsScreen : public Screen {
public:
    SettingsScreen(App* app, const AssetManager* assets);
    void onEnter() override;
    void update(float dt, sf::Vector2f mouse) override;
    void onResize(sf::Vector2u size) override;
    void draw(sf::RenderTarget& target) const override;
    bool handleEvent(const sf::Event& event, sf::Vector2f mouse) override;

private:
    App* m_app = nullptr;
    sf::FloatRect m_backBtn{};
    bool m_backHovered = false;
};