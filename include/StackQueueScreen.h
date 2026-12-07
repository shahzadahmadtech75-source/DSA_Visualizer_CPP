#pragma once
#include "Screen.h"
#include "DataStructures.h"
#include <vector>
#include "UITheme.h"
#include <string>

class App;

class StackQueueScreen : public Screen {
public:
    StackQueueScreen(App* app, const AssetManager* assets);
    ~StackQueueScreen() override;

    void onEnter() override;
    void update(float dt, sf::Vector2f mouse) override;
    void onResize(sf::Vector2u size) override;
    void draw(sf::RenderTarget& target) const override;
    bool handleEvent(const sf::Event& event, sf::Vector2f mouse) override;

private:
    void layout();
    void drawHeader(sf::RenderTarget& target) const;
    void drawControls(sf::RenderTarget& target) const;
    void drawStackVisualizer(sf::RenderTarget& target) const;
    void drawQueueVisualizer(sf::RenderTarget& target) const;
    void drawInfoPanel(sf::RenderTarget& target) const;
    
    // Animation state
    void startAnimation(float duration);
    void tickAnimation(float dt);

    App* m_app = nullptr;

    // Core Data
    VisualStack m_stack;
    VisualQueue m_queue;

    // Mode: 0 = Stack, 1 = Queue
    int m_mode = 0;

    // Input & Feedback
    std::string m_inputStr;
    bool m_isTyping = false;
    std::string m_message;
    sf::Color m_msgColor = Theme::TextSecondary;

    // Animation
    float m_animTime = 0.f;
    float m_animDuration = 0.f;
    bool m_isAnimating = false;
    int m_animElementVal = 0;
    enum class AnimType { None, Insert, Remove, Highlight };
    AnimType m_animType = AnimType::None;

    // UI Rects
    sf::FloatRect m_backBtn{};
    bool m_backHovered = false;
    sf::FloatRect m_tabRects[2]{};
    sf::FloatRect m_pushBtn{}, m_popBtn{}, m_peekBtn{};
    sf::FloatRect m_clearBtn{};
    sf::FloatRect m_inputRect{};
};