#pragma once
#include "Screen.h"
#include "BSTStructures.h"
#include "UITheme.h"
#include <vector>
#include <string>
#include <map>

class App;

class BSTScreen : public Screen {
public:
    BSTScreen(App* app, const AssetManager* assets);
    ~BSTScreen() override;

    void onEnter() override;
    void update(float dt, sf::Vector2f mouse) override;
    void onResize(sf::Vector2u size) override;
    void draw(sf::RenderTarget& target) const override;
    bool handleEvent(const sf::Event& event, sf::Vector2f mouse) override;

private:
    void layout();
    void drawHeader(sf::RenderTarget& target) const;
    void drawControls(sf::RenderTarget& target) const;
    void drawTree(sf::RenderTarget& target) const;
    void drawInfoPanel(sf::RenderTarget& target) const;

    // Layout Engine
    void computeLayout() const;
    void assignPositions(BSTNode* node, float x, float y, float xOffset);
    void drawNode(sf::RenderTarget& target, const RenderBSTNode& n, const sf::Font& f) const;
        mutable float m_renderScale = 1.f;
    App* m_app = nullptr;
    BinarySearchTree m_tree;

    // UI State
    std::string m_inputStr;
    bool m_isTyping = false;
    std::string m_message;
    sf::Color m_msgColor = Theme::TextSecondary;
    
    int m_selTraversal = 0; // 0=In, 1=Pre, 2=Post, 3=Level
    std::string m_traversalOutput;

    // Animation & State Highlighting
    int m_highlightVal = -9999;
    std::vector<int> m_searchPath;
    int m_newNodeVal = -9999;
    float m_animTime = 0.f;
    float m_animDuration = 0.4f;
    bool m_isAnimating = false;

    // Layout Cache
        mutable std::map<int, sf::Vector2f> m_nodePositions;
    mutable std::vector<RenderBSTNode> m_renderNodes;

    // UI Rects
    sf::FloatRect m_backBtn{};
    sf::FloatRect m_inputRect{};
    sf::FloatRect m_insBtn{}, m_searchBtn{}, m_delBtn{}, m_clearBtn{};
    sf::FloatRect m_minBtn{}, m_maxBtn{};
    sf::FloatRect m_travBtn{}, m_travSelectorRect{};
};