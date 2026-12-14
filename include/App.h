#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>
#include <string>

#include "AssetManager.h"
#include "Sidebar.h"
#include "UITheme.h"

class Screen;

enum class Section {
    Home,
    Sorting,
    Searching,
    StackQueue,
    LinkedList,
    BinarySearchTree,
    GraphAlgorithms,
    Settings
};

class App {
public:
    App();
    ~App();
    int run();

    // Navigation API used by screens.
    void navigateTo(Section s);

    // Accessors
    sf::RenderWindow& window() { return m_window; }
    const sf::RenderWindow& window() const { return m_window; }
    const AssetManager& assets() const { return m_assets; }
    const sf::Font& font() const { return m_assets.font(); }
    Section currentSection() const { return m_section; }
    sf::Vector2f mouseWorld() const { return m_mouse; }

    // Sidebar width adjusts with layout.
    float sidebarWidth() const;

private:
    void createScreens();
    void rebuildCurrentScreen();
    void handleEvent(const sf::Event& event);
    void update(float dt);
    void render();

    static constexpr unsigned kDefaultW = 1280;
    static constexpr unsigned kDefaultH = 800;

    sf::RenderWindow m_window;
    AssetManager     m_assets;
    Sidebar          m_sidebar;

    std::unique_ptr<Screen> m_current;
    Section                 m_section = Section::Home;

    sf::Vector2f m_mouse{0.f, 0.f};
    sf::Clock    m_clock;

    // --- Added for UI polish & transitions ---
    float        m_screenFade = 0.f;      // 150ms screen transition fade-out
    sf::Vector2u m_lastSize   = {kDefaultW, kDefaultH};

    void layoutSidebar();
};