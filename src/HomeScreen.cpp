#include "HomeScreen.h"
#include "App.h"
#include "UITheme.h"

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
    struct Def { const char* t; const char* d; const char* id; sf::Color c; };
    const Def defs[] = {
        {"Sorting",            "Visualize sorting algorithms step by step.",              "S",  Theme::Accent},
        {"Searching",          "Understand how searching algorithms locate elements.",      "Q",  Theme::Accent2},
        {"Stack & Queue",      "Explore linear data structures and their operations.",     "L",  sf::Color(255,181,110)},
        {"Linked List",        "Understand nodes, pointers and traversal.",                "N",  sf::Color(180,146,255)},
        {"Binary Search Tree", "Visualize tree insertion, deletion and traversal.",        "T",  sf::Color(255,120,180)},
        {"Graph Algorithms",   "Explore graph traversal and shortest paths.",              "G",  sf::Color(100,220,255)},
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
    const float padding = 28.f;
    const float top = Theme::HeaderHeight + 24.f;

    const float availW = static_cast<float>(m_viewport.x) - side - padding * 2.f;
    const float availH = static_cast<float>(m_viewport.y) - top - padding;

    int cols = 3;
    if (availW < 700.f) cols = 2;
    if (availW < 460.f) cols = 1;

    const float gapX = 20.f;
    const float gapY = 20.f;
    const float cardW = (availW - gapX * (cols - 1)) / cols;
    const float cardH = 210.f;

    for (size_t i = 0; i < m_cards.size(); ++i) {
        int r = static_cast<int>(i) / cols;
        int c = static_cast<int>(i) % cols;
        float x = side + padding + c * (cardW + gapX);
        float y = top + r * (cardH + gapY);
        m_cards[i].setBounds({{x, y}, {cardW, cardH}});
    }
    (void)availH;
}

void HomeScreen::update(float dt, sf::Vector2f mouse) {
    (void)dt;
    for (auto& c : m_cards) c.setHovered(c.getBounds().contains(mouse));
}

bool HomeScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse) {
    if (const auto* mb = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mb->button == sf::Mouse::Button::Left) {
            for (auto& c : m_cards)
                if (c.handleClick(mouse)) return true;
        }
    }
    return false;
}

void HomeScreen::drawHeader(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;

    sf::RectangleShape header({static_cast<float>(m_viewport.x) - side, Theme::HeaderHeight});
    header.setPosition({side, 0.f});
    header.setFillColor(Theme::HeaderBg);
    target.draw(header);

    sf::RectangleShape line({static_cast<float>(m_viewport.x) - side, 1.f});
    line.setPosition({side, Theme::HeaderHeight - 1.f});
    line.setFillColor(Theme::Border);
    target.draw(line);

    sf::Text title(f, "AlgoVision", 24);
    title.setFillColor(Theme::TextPrimary);
    title.setStyle(sf::Text::Bold);
    title.setPosition({side + 28.f, 16.f});
    target.draw(title);

    sf::Text sub(f, "Explore Data Structures & Algorithms", Theme::Small);
    sub.setFillColor(Theme::TextSecondary);
    sub.setPosition({side + 28.f, 46.f});
    target.draw(sub);

    sf::Text ver(f, "v0.1.0", Theme::Small);
    ver.setFillColor(Theme::TextMuted);
    auto vb = ver.getLocalBounds();
    ver.setPosition({
        static_cast<float>(m_viewport.x) - 28.f - vb.size.x,
        30.f
    });
    target.draw(ver);
}

void HomeScreen::draw(sf::RenderTarget& target) const {
    drawHeader(target);

    if (m_assets) {
        const sf::Font& f = m_assets->font();
        const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
        sf::Text sectionTitle(f, "Modules", 18);
        sectionTitle.setFillColor(Theme::TextPrimary);
        sectionTitle.setPosition({side + 28.f, Theme::HeaderHeight + 18.f});
        // Note: cards start slightly below; we already offset layout by +24.

        // Draw a section header above cards.
        target.draw(sectionTitle);
    }

    for (const auto& c : m_cards) c.draw(target);
}

void HomeScreen::onResize(sf::Vector2u size) {
    m_viewport = size;
    layoutCards();
}