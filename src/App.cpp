#include "App.h"
#include "Screen.h"
#include "HomeScreen.h"
#include "ModuleScreen.h"
#include "SettingsScreen.h"
#include "SortingScreen.h"
#include "SearchingScreen.h"
#include "StackQueueScreen.h"
#include "LinkedListScreen.h" 
#include "BSTScreen.h" 
#include "GraphScreen.h"

// Add the Settings Manager Include
#include "SettingsManager.h"

#include <optional>

App::~App() = default;

App::App()
    : m_window(sf::VideoMode({kDefaultW, kDefaultH}),
               "AlgoVision  -  DSA Visualizer",
               sf::Style::Default) {
    m_window.setVerticalSyncEnabled(true);

    // Apply the saved theme immediately on launch
    SettingsManager::getInstance().applyTheme();

    // Handle start maximized preference
    if (SettingsManager::getInstance().startMaximized) {
        // Optional: If you have a maximized window mode, apply it here
        // m_window.setSize(sf::VideoMode::getDesktopMode().size); 
    }

    m_sidebar.init(m_assets.font(), this);
    layoutSidebar();
    m_sidebar.setActive(0);

    createScreens();
}

void App::createScreens() {
    m_section = Section::Home;
    m_current = std::make_unique<HomeScreen>(this, &m_assets);
    if (m_current) {
        m_current->bind(this, &m_assets);
        m_current->onResize(m_window.getSize());
        m_current->onEnter();
    }
}

void App::rebuildCurrentScreen() {
    auto makeModule = [this](const std::string& title,
                             const std::string& desc,
                             Section s) {
        auto screen = std::make_unique<ModuleScreen>(this, &m_assets, title, desc, s);
        screen->bind(this, &m_assets);
        m_current = std::move(screen);
    };

    switch (m_section) {
        case Section::Home: {
            auto s = std::make_unique<HomeScreen>(this, &m_assets);
            s->bind(this, &m_assets);
            m_current = std::move(s);
            break;
        }

        case Section::Sorting: {
            auto s = std::make_unique<SortingScreen>(this, &m_assets);
            s->bind(this, &m_assets);
            m_current = std::move(s);
            break;
        }
        case Section::Searching: {
            auto s = std::make_unique<SearchingScreen>(this, &m_assets);
            s->bind(this, &m_assets);
            m_current = std::move(s);
            break;
        }
        case Section::StackQueue: {
            auto s = std::make_unique<StackQueueScreen>(this, &m_assets);
            s->bind(this, &m_assets);
            m_current = std::move(s);
            break;
        }
        case Section::LinkedList: {
            auto s = std::make_unique<LinkedListScreen>(this, &m_assets);
            s->bind(this, &m_assets);
            m_current = std::move(s);
            break;
        }
        case Section::BinarySearchTree: {
            auto s = std::make_unique<BSTScreen>(this, &m_assets);
            s->bind(this, &m_assets);
            m_current = std::move(s);
            break;
        }
        case Section::GraphAlgorithms: {
            auto s = std::make_unique<GraphScreen>(this, &m_assets);
            s->bind(this, &m_assets);
            m_current = std::move(s);
            break;
        }
        case Section::Settings: {
            auto s = std::make_unique<SettingsScreen>(this, &m_assets);
            s->bind(this, &m_assets);
            m_current = std::move(s);
            break;
        }
    }

    if (m_current) {
        m_current->onResize(m_window.getSize());
        m_current->onEnter();
    }
}

void App::navigateTo(Section s) {
    if (s == m_section && m_current) return;
    m_section = s;
    m_sidebar.setActive(static_cast<int>(s));
    rebuildCurrentScreen();
}

float App::sidebarWidth() const {
    return m_sidebar.width();
}

void App::layoutSidebar() {
    m_sidebar.layout(m_window.getSize());
}

void App::handleEvent(const sf::Event& event) {
    if (event.is<sf::Event::Closed>()) {
        m_window.close();
        return;
    }

    if (const auto* rs = event.getIf<sf::Event::Resized>()) {
        sf::FloatRect visible({0.f, 0.f},
                              {static_cast<float>(rs->size.x),
                               static_cast<float>(rs->size.y)});
        m_window.setView(sf::View(visible));
        layoutSidebar();
        if (m_current) m_current->onResize(rs->size);
        return;
    }

    // Update mouse in screen coords
    sf::Vector2i mp = sf::Mouse::getPosition(m_window);
    m_mouse = m_window.mapPixelToCoords(mp);

    // Sidebar gets first crack (it owns nav)
    if (m_sidebar.handleEvent(event, m_mouse)) {
        // Sidebar may have navigated; ensure current screen is fresh
        return;
    }
    if (m_current) m_current->handleEvent(event, m_mouse);
}

void App::update(float dt) {
    sf::Vector2i mp = sf::Mouse::getPosition(m_window);
    m_mouse = m_window.mapPixelToCoords(mp);

    m_sidebar.update(m_mouse);
    if (m_current) m_current->update(dt, m_mouse);
}

void App::render() {
    // This clear command now respects the dynamic theme!
    m_window.clear(Theme::BgDark); 
    m_sidebar.draw(m_window);
    if (m_current) m_current->draw(m_window);
    m_window.display();
}

int App::run() {
    while (m_window.isOpen()) {
        float dt = m_clock.restart().asSeconds();
        while (const std::optional ev = m_window.pollEvent()) {
            handleEvent(*ev);
        }
        update(dt);
        render();
    }
    return 0;
}