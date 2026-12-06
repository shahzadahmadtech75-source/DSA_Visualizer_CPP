#pragma once
#include "Screen.h"
#include <string>

enum class Section : int;
class App;
class ModuleScreen : public Screen {
public:
    ModuleScreen(App* app,
                 const AssetManager* assets,
                 std::string title,
                 std::string description,
                 Section section);

    void onEnter() override;
    void update(float dt, sf::Vector2f mouse) override;
    void onResize(sf::Vector2u size) override;
    void draw(sf::RenderTarget& target) const override;
    bool handleEvent(const sf::Event& event, sf::Vector2f mouse) override;

private:
    void layout();
    void drawHeader(sf::RenderTarget& target) const;
    void drawVisualizationPanel(sf::RenderTarget& target) const;
    void drawInfoPanel(sf::RenderTarget& target) const;

    App* m_app = nullptr;
    std::string m_title;
    std::string m_description;
    Section m_section;

    sf::FloatRect m_backBtn{};
    bool m_backHovered = false;

    sf::FloatRect m_vizPanel{};
    sf::FloatRect m_infoPanel{};
};