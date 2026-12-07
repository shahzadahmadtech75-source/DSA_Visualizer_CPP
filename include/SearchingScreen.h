#pragma once
#include "Screen.h"
#include "SearchAlgorithms.h"
#include "SearchAnimationController.h"
#include <vector>
#include <string>

class App;

class SearchingScreen : public Screen {
public:
    SearchingScreen(App* app, const AssetManager* assets);
    ~SearchingScreen() override;

    void onEnter() override;
    void update(float dt, sf::Vector2f mouse) override;
    void onResize(sf::Vector2u size) override;
    void draw(sf::RenderTarget& target) const override;
    bool handleEvent(const sf::Event& event, sf::Vector2f mouse) override;

private:
void stepOnce(); 
    void layout();
    void generateRandomArray(size_t size);
    void resetSearch();
    void prepareScript();
    void applyPendingSteps();
    
    void drawHeader(sf::RenderTarget& target) const;
    void drawControls(sf::RenderTarget& target) const;
    void drawVisualizer(sf::RenderTarget& target) const;
    void drawStatsPanel(sf::RenderTarget& target) const;
    void drawInfoPanel(sf::RenderTarget& target) const;
    void drawLegend(sf::RenderTarget& target) const;

    App* m_app = nullptr;

    // Data & Animation
    std::vector<int> m_array;
    int m_target = 42;
    SearchAlgorithms::Algorithm m_algo = SearchAlgorithms::Algorithm::Linear;
    
    SearchAnimationController m_controller;
    
    // Visual State
    int m_currentIdx = -1;
    int m_low = -1;
    int m_high = -1;
    int m_mid = -1;
    int m_foundIdx = -1;
    bool m_isNotFound = false;
    float m_visualTime = 0.f;
    
    // Cached UI
    mutable sf::FloatRect m_infoRect{};
    mutable float m_infoContentH = 0.f;
    mutable float m_infoScroll = 0.f;

    // Layout Rects
    sf::FloatRect m_backBtn{};
    bool m_backHovered = false;
    sf::FloatRect m_playBtn{}, m_pauseBtn{}, m_stepBtn{}, m_resetBtn{};
    sf::FloatRect m_randomBtn{}, m_targetInputRect{};
    sf::FloatRect m_algoRects[2]{};
    sf::FloatRect m_speedTrack{};
    float m_speedX = 0.5f;
    int   m_speed = 40;
    float m_speedMin = 4.f;
    float m_speedMax = 200.f;

    size_t m_lastAppliedIndex = 0;
    std::string m_targetInputStr;
    bool m_isTypingTarget = false;
};