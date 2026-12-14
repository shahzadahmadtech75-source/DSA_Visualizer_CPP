#include "HomeScreen.h"
#include "App.h"
#include "UITheme.h"
#include "SettingsManager.h"
#include <sstream>
#include <string>

HomeScreen::HomeScreen(App* app, const AssetManager* assets) {
    m_app = app;
    m_assets = assets;
    buildCards();
}

void HomeScreen::onEnter() { layoutCards(); }

void HomeScreen::buildCards() {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();

    m_cards.clear();
    struct Def { 
        const char* t; 
        const char* d; 
        const char* id; 
        const char* meta;
        sf::Color c; 
    };
    const Def defs[] = {
        {"Sorting",            "Visualize sorting algorithms step by step.",              "S",  "6 Algorithms",   Theme::Accent},
        {"Searching",          "Understand how searching algorithms locate elements.",      "Q",  "2 Algorithms",   Theme::Accent2},
        {"Stack & Queue",      "Explore linear data structures and their operations.",     "L",  "11 Operations",  sf::Color(255,181,110)},
        {"Linked List",        "Understand nodes, pointers and traversal.",                "N",  "3 List Types",   sf::Color(180,146,255)},
        {"Binary Search Tree", "Visualize tree insertion, deletion and traversal.",        "T",  "4 Traversals",   sf::Color(255,120,180)},
        {"Graph Algorithms",   "Explore graph traversal and shortest paths.",              "G",  "5 Algorithms",   sf::Color(100,220,255)},
    };

    for (const auto& d : defs) {
        Card c(f, d.t, d.d, d.id, d.c);
        Section s = Section::Home;
        std::string title = d.t;
        if (title == "Sorting")                  s = Section::Sorting;
        else if (title == "Searching")           s = Section::Searching;
        else if (title == "Stack & Queue")       s = Section::StackQueue;
        else if (title == "Linked List")         s = Section::LinkedList;
        else if (title == "Binary Search Tree")  s = Section::BinarySearchTree;
        else if (title == "Graph Algorithms")    s = Section::GraphAlgorithms;
        
        m_cards.push_back(std::move(c));
        m_cards.back().setOnOpen([this, s]() { if (m_app) m_app->navigateTo(s); });
    }
}

void HomeScreen::layoutCards() {
    if (!m_app) return;
    const float side = m_app->sidebarWidth();
    const float pad = 28.f;
    const float top = 218.f; // right below stats strip + section title

    const float availW = static_cast<float>(m_viewport.x) - side - pad * 2.f;

    int cols = 3;
    if (availW < 780.f) cols = 2;
    if (availW < 480.f) cols = 1;

    const float gapX = 20.f;
    const float gapY = 20.f;
    const float cardW = (availW - gapX * (cols - 1)) / cols;
    const float cardH = 195.f;

    for (size_t i = 0; i < m_cards.size(); ++i) {
        int r = static_cast<int>(i) / cols;
        int c = static_cast<int>(i) % cols;
        float x = side + pad + c * (cardW + gapX);
        float y = top + r * (cardH + gapY);
        m_cards[i].setBounds({{x, y}, {cardW, cardH}});
    }

    // Quick Access Settings button (top right of hero)
    m_settingsQuickBtn = {{static_cast<float>(m_viewport.x) - pad - 130.f, 40.f}, {120.f, 32.f}};
}

void HomeScreen::update(float dt, sf::Vector2f mouse) {
    (void)dt;
    for (auto& c : m_cards) c.setHovered(c.getBounds().contains(mouse));
    m_settingsQuickHovered = m_settingsQuickBtn.contains(mouse);
}

bool HomeScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse) {
    if (const auto* mb = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mb->button == sf::Mouse::Button::Left) {
            if (m_settingsQuickBtn.contains(mouse)) {
                if (m_app) m_app->navigateTo(Section::Settings);
                return true;
            }
            for (auto& c : m_cards)
                if (c.handleClick(mouse)) return true;
        }
    }
    return false;
}

void HomeScreen::drawHero(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 28.f;

    // Hero Card Background
   sf::FloatRect heroRect{{side + pad, 20.f}, 
                       {static_cast<float>(m_viewport.x) - side - pad * 2.f, 96.f}};
    sf::RectangleShape bg({heroRect.size.x, heroRect.size.y});
    bg.setPosition(heroRect.position);
    bg.setFillColor(Theme::CardBg);
    bg.setOutlineColor(Theme::Border);
    bg.setOutlineThickness(1.f);
    target.draw(bg);

    // Left accent bar
    sf::RectangleShape accentBar({6.f, heroRect.size.y});
    accentBar.setPosition(heroRect.position);
    accentBar.setFillColor(Theme::Accent);
    target.draw(accentBar);

    // Welcome text
    sf::Text welcome(f, "Welcome to AlgoVision", 22);
    welcome.setFillColor(Theme::TextPrimary);
    welcome.setStyle(sf::Text::Bold);
    welcome.setPosition({heroRect.position.x + 24.f, heroRect.position.y + 12.f});
    target.draw(welcome);

    sf::Text tagline(f, "Visualize. Understand. Master DSA.", Theme::Body);
    tagline.setFillColor(Theme::Accent);
    tagline.setPosition({heroRect.position.x + 24.f, heroRect.position.y + 42.f});
    target.draw(tagline);

    sf::Text desc(f, "Select a module below to explore interactive data structures and algorithms.", Theme::Small);
    desc.setFillColor(Theme::TextSecondary);
    desc.setPosition({heroRect.position.x + 24.f, heroRect.position.y + 66.f});
    target.draw(desc);

    // Quick Settings button
    sf::RectangleShape btnBg({m_settingsQuickBtn.size.x, m_settingsQuickBtn.size.y});
    btnBg.setPosition(m_settingsQuickBtn.position);
    btnBg.setFillColor(m_settingsQuickHovered ? Theme::CardHover : Theme::BgDark);
    btnBg.setOutlineColor(Theme::Border);
    btnBg.setOutlineThickness(1.f);
    target.draw(btnBg);

    sf::Text btnTxt(f, "Settings", Theme::Small);
    btnTxt.setFillColor(Theme::TextPrimary);
    auto b = btnTxt.getLocalBounds();
    btnTxt.setPosition({m_settingsQuickBtn.position.x + (m_settingsQuickBtn.size.x - b.size.x)*0.5f - b.position.x,
                        m_settingsQuickBtn.position.y + (m_settingsQuickBtn.size.y - b.size.y)*0.5f - b.position.y - 2.f});
    target.draw(btnTxt);
}

void HomeScreen::drawStatsStrip(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 28.f;
    const float W = static_cast<float>(m_viewport.x) - side - pad * 2.f;

    float y = 128.f; // directly below the new hero (20 + 96 + 12 gap)
    float statH = 52.f;
    float gap = 14.f;
    float boxW = (W - gap * 3.f) / 4.f;

    struct Stat { const char* label; const char* value; sf::Color col; };
    Stat stats[4] = {
        {"Modules", "6", Theme::Accent},
        {"Algorithms", "13", Theme::Accent2},
        {"Data Structures", "5", sf::Color(255, 181, 110)},
        {"Operations", "50+", sf::Color(180, 146, 255)}
    };

    for (int i = 0; i < 4; ++i) {
        sf::FloatRect r{{side + pad + i * (boxW + gap), y}, {boxW, statH}};
        sf::RectangleShape bg({r.size.x, r.size.y});
        bg.setPosition(r.position);
        bg.setFillColor(Theme::CardBg);
        bg.setOutlineColor(Theme::Border);
        bg.setOutlineThickness(1.f);
        target.draw(bg);

        sf::RectangleShape dot({4.f, statH - 16.f});
        dot.setPosition({r.position.x + 12.f, r.position.y + 8.f});
        dot.setFillColor(stats[i].col);
        target.draw(dot);

        sf::Text val(f, stats[i].value, 18);
        val.setFillColor(Theme::TextPrimary);
        val.setStyle(sf::Text::Bold);
        val.setPosition({r.position.x + 26.f, r.position.y + 8.f});
        target.draw(val);

        sf::Text lbl(f, stats[i].label, Theme::Small);
        lbl.setFillColor(Theme::TextSecondary);
        lbl.setPosition({r.position.x + 26.f, r.position.y + 30.f});
        target.draw(lbl);
    }

    // Section Title
    sf::Text sec(f, "Learning Modules", 16);
    sec.setFillColor(Theme::TextPrimary);
    sec.setStyle(sf::Text::Bold);
    sec.setPosition({side + pad, y + statH + 18.f});
    target.draw(sec);
}

void HomeScreen::draw(sf::RenderTarget& target) const {
    drawHero(target);
    drawStatsStrip(target);
    for (const auto& c : m_cards) c.draw(target);
}

void HomeScreen::onResize(sf::Vector2u size) {
    m_viewport = size;
    layoutCards();
}