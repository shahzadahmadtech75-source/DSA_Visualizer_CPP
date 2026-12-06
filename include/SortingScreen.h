#pragma once
#include "Screen.h"
#include "SortingAlgorithms.h"
#include "SortingVisualizer.h"
#include "AnimationController.h"
#include <vector>
#include <string>

class App;
class Button;

class SortingScreen : public Screen {
public:
    SortingScreen(App* app, const AssetManager* assets);
    ~SortingScreen() override;

    void onEnter() override;
    void update(float dt, sf::Vector2f mouse) override;
    void onResize(sf::Vector2u size) override;
    void draw(sf::RenderTarget& target) const override;
    bool handleEvent(const sf::Event& event, sf::Vector2f mouse) override;

private:
    void buildControls();
    void layout();
    void generateRandomArray(size_t size);
    void resetArray();
    void prepareScript();                 // generate steps for current array+algo
    void applyPendingSteps();             // called from update
    void drawHeader(sf::RenderTarget& target) const;
    void drawControlPanel(sf::RenderTarget& target) const;
    void drawStatsPanel(sf::RenderTarget& target) const;
    void drawInfoPanel(sf::RenderTarget& target) const;
    void drawAlgoSelector(sf::RenderTarget& target) const;
    void drawSpeedSlider(sf::RenderTarget& target) const;

    App* m_app = nullptr;

    // Array + animation
    SortingVisualizer m_visualizer;
    AnimationController m_controller;
    std::vector<int> m_original;      // pristine copy for Reset
    SortingAlgorithms::Algorithm m_algo = SortingAlgorithms::Algorithm::Bubble;
    float m_visualTime = 0.f;         // elapsed visualization time (seconds)

    // Array params
    int m_size = 30;
    int m_minValue = 5;
    int m_maxValue = 100;
    std::string m_customInput;
    bool m_customFocused = false;

    // UI state
    sf::FloatRect m_backBtn{};
    bool m_backHovered = false;
    sf::FloatRect m_playBtn{}, m_pauseBtn{}, m_stepBtn{}, m_resetBtn{};
    sf::FloatRect m_randomBtn{}, m_customApplyBtn{};
    sf::FloatRect m_algoRects[6]{};
    sf::FloatRect m_speedTrack{};
    float m_speedX = 0.5f;
    float m_speedMin = 4.f;
    float m_speedMax = 400.f;
    int  m_speed = 40;

        // Info panel scrolling
    mutable float m_infoScroll    = 0.f;   // current scroll offset in pixels
    mutable float m_infoContentH  = 0.f;   // cached content height (set during draw)
    mutable sf::FloatRect m_infoRect{};    // cached bounds, used for wheel hit-testing

    // Cached last applied step index so update() knows what to feed visualizer
    size_t m_lastAppliedIndex = 0;
    size_t m_prevControllerIndex = 0;
};