#pragma once
#include "Screen.h"
#include "LinkedListStructures.h"
#include "UITheme.h"
#include <vector>
#include <string>

class App;

class LinkedListScreen : public Screen {
public:
    LinkedListScreen(App* app, const AssetManager* assets);
    ~LinkedListScreen() override;

    void onEnter() override;
    void update(float dt, sf::Vector2f mouse) override;
    void onResize(sf::Vector2u size) override;
    void draw(sf::RenderTarget& target) const override;
    bool handleEvent(const sf::Event& event, sf::Vector2f mouse) override;

private:
    void layout();
    void drawHeader(sf::RenderTarget& target) const;
    void drawControls(sf::RenderTarget& target) const;
    void drawVisualizer(sf::RenderTarget& target) const;
    void drawInfoPanel(sf::RenderTarget& target) const;

    App* m_app = nullptr;
    LinkedList m_list;

    // UI State
    std::string m_valInputStr;
    std::string m_posInputStr;
    bool m_isTypingVal = false;
    bool m_isTypingPos = false;
    std::string m_message;
    sf::Color m_msgColor = Theme::TextSecondary;

    // Animation
    float m_animTime = 0.f;
    float m_animDuration = 0.3f;
    bool m_isAnimating = false;
    
    int m_highlightIdx = -1;
    int m_searchingIdx = -1;
    int m_newNodeData = -1;
    int m_animInsertPos = -1;

    // Layout Rects
    sf::FloatRect m_backBtn{}, m_tabRects[3]{};
    sf::FloatRect m_insFrontBtn{}, m_insEndBtn{}, m_insPosBtn{};
    sf::FloatRect m_delFrontBtn{}, m_delEndBtn{}, m_delPosBtn{};
    sf::FloatRect m_searchBtn{}, m_updateBtn{}, m_clearBtn{};
    sf::FloatRect m_valInputRect{}, m_posInputRect{};
};