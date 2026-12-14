#pragma once
#include "Screen.h"
#include "Card.h"
#include <memory>
#include <vector>

class App;

class HomeScreen : public Screen {
public:
    HomeScreen(App* app, const AssetManager* assets);

    void onEnter() override;
    void update(float dt, sf::Vector2f mouse) override;
    void onResize(sf::Vector2u size) override;
    void draw(sf::RenderTarget& target) const override;
    bool handleEvent(const sf::Event& event, sf::Vector2f mouse) override;

private:
    void buildCards();
    void layoutCards();
    void drawHero(sf::RenderTarget& target) const;
    void drawStatsStrip(sf::RenderTarget& target) const;

    App* m_app = nullptr;
    std::vector<Card> m_cards;
    sf::FloatRect m_settingsQuickBtn{};
    bool m_settingsQuickHovered = false;
};