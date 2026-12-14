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
#include "SettingsManager.h"

#include <optional>
#include <cstdint>

App::~App() = default;

App::App()
    : m_window(sf::VideoMode({kDefaultW, kDefaultH}),
               "AlgoVision  -  DSA Visualizer",
               sf::Style::Default) {
    SettingsManager::getInstance().applyTheme();

    if (SettingsManager::getInstance().startMaximized) {
        m_window.setSize(sf::VideoMode::getDesktopMode().size);
        m_window.setPosition({0, 0});
    }

    m_window.setVerticalSyncEnabled(true);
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
    m_screenFade = 0.15f; // trigger transition fade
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
        m_lastSize = rs->size;
        sf::FloatRect visible({0.f, 0.f},
                              {static_cast<float>(rs->size.x),
                               static_cast<float>(rs->size.y)});
        m_window.setView(sf::View(visible));
        layoutSidebar();
        if (m_current) m_current->onResize(rs->size);
        return;
    }

    sf::Vector2i mp = sf::Mouse::getPosition(m_window);
    m_mouse = m_window.mapPixelToCoords(mp);

    if (m_sidebar.handleEvent(event, m_mouse)) {
        return;
    }
    if (m_current) m_current->handleEvent(event, m_mouse);
}

void App::update(float dt) {
    if (m_screenFade > 0.f) {
        m_screenFade -= dt;
        if (m_screenFade < 0.f) m_screenFade = 0.f;
    }

    sf::Vector2i mp = sf::Mouse::getPosition(m_window);
    m_mouse = m_window.mapPixelToCoords(mp);

    m_sidebar.update(m_mouse);
    if (m_current) m_current->update(dt, m_mouse);
}

void App::render() {
    m_window.clear(Theme::BgDark);
    m_sidebar.draw(m_window);
    if (m_current) m_current->draw(m_window);

    // Draw smooth screen-transition fade overlay if active
    if (m_screenFade > 0.f) {
        sf::RectangleShape fade(sf::Vector2f(
            static_cast<float>(m_window.getSize().x),
            static_cast<float>(m_window.getSize().y)));
        fade.setFillColor(sf::Color(0, 0, 0, static_cast<std::uint8_t>((m_screenFade / 0.15f) * 100.f)));
        m_window.draw(fade);
    }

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