#include "SearchingScreen.h"
#include "App.h"
#include "UITheme.h"
#include <sstream>
#include <random>
#include <algorithm>
#include <cmath>

namespace {
std::mt19937& rng() {
    static std::mt19937 g(std::random_device{}());
    return g;
}
}

SearchingScreen::SearchingScreen(App* app, const AssetManager* assets)
    : m_app(app) {
    m_assets = assets;
    generateRandomArray(20);
    m_targetInputStr = std::to_string(m_target);
}

SearchingScreen::~SearchingScreen() = default;

void SearchingScreen::onEnter() { layout(); }

void SearchingScreen::onResize(sf::Vector2u size) {
    m_viewport = size;
    layout();
}

void SearchingScreen::layout() {
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 24.f;
    const float top = Theme::HeaderHeight + 84.f;
    const float W = static_cast<float>(m_viewport.x);
    const float H = static_cast<float>(m_viewport.y);

    m_backBtn = {{side + pad, 20.f}, {96.f, 32.f}};

    // Algo buttons
    m_algoRects[0] = {{side + pad, top - 8.f}, {140.f, 30.f}};
    m_algoRects[1] = {{side + pad + 146.f, top - 8.f}, {140.f, 30.f}};

    // Row 2: Array controls + Start
    float y2 = top + 34.f;
    m_randomBtn = {{side + pad, y2}, {140.f, 30.f}};
    m_targetInputRect = {{side + pad + 150.f, y2}, {100.f, 30.f}};
    
    m_playBtn   = {{side + pad + 270.f, y2}, {80.f,  30.f}};
    m_pauseBtn  = {{side + pad + 360.f, y2}, {80.f,  30.f}};
    m_stepBtn   = {{side + pad + 450.f, y2}, {100.f, 30.f}};
    m_resetBtn  = {{side + pad + 560.f, y2}, {90.f,  30.f}};
    
    m_speedTrack = {{side + pad + 680.f, y2 + 10.f},
                    {std::max(80.f, W - (side + pad + 680.f) - pad - 120.f), 10.f}};
}

void SearchingScreen::generateRandomArray(size_t size) {
    if (size < 1) size = 1;
    m_array.resize(size);
    
    // Generate a sorted array by default so Binary Search works immediately
    int current = 10;
    for (size_t i = 0; i < size; ++i) {
        current += (std::uniform_int_distribution<int>(1, 15)(rng()));
        m_array[i] = current;
    }
    
    resetSearch();
}

void SearchingScreen::resetSearch() {
    m_controller.clear();
    m_lastAppliedIndex = 0;
    m_currentIdx = -1;
    m_low = -1; m_high = -1; m_mid = -1;
    m_foundIdx = -1;
    m_isNotFound = false;
    m_visualTime = 0.f;
    m_infoScroll = 0.f;
}

void SearchingScreen::prepareScript() {
    m_target = std::stoi(m_targetInputStr);
    resetSearch();
    
    auto script = SearchAlgorithms::generate(m_array, m_target, m_algo);
    m_controller.setScript(std::move(script));
    m_controller.setSpeed(static_cast<float>(m_speed));
}

void SearchingScreen::applyPendingSteps() {
    const size_t idx = m_controller.currentIndex();
    while (m_lastAppliedIndex < idx) {
        const auto* step = m_controller.stepAt(m_lastAppliedIndex);
        if (!step) break;

        switch (step->kind) {
            case SearchStepKind::Compare:
                m_currentIdx = step->a;
                ++m_controller.stats().comparisons;
                break;
            case SearchStepKind::Eliminate:
                m_low = step->low;
                m_high = step->high;
                break;
            case SearchStepKind::UpdateMid:
                m_mid = step->mid;
                break;
            case SearchStepKind::Found:
                m_foundIdx = step->a;
                m_currentIdx = step->a;
                break;
            case SearchStepKind::NotFound:
                m_isNotFound = true;
                break;
        }
        ++m_lastAppliedIndex;
    }
}

void SearchingScreen::stepOnce() {
    if (m_controller.totalSteps() == 0) prepareScript();
    
    // Force the controller into paused state
    m_controller.stepForward(); 
    
    // Manually advance exactly one step and apply it
    size_t applied = m_controller.advanceOne();
    if (applied != static_cast<size_t>(-1)) {
        const auto* st = m_controller.stepAt(applied);
        if (st) {
            switch (st->kind) {
                case SearchStepKind::Compare:
                    m_currentIdx = st->a;
                    ++m_controller.stats().comparisons;
                    break;
                case SearchStepKind::Eliminate:
                    m_low = st->low;
                    m_high = st->high;
                    break;
                case SearchStepKind::UpdateMid:
                    m_mid = st->mid;
                    break;
                case SearchStepKind::Found:
                    m_foundIdx = st->a;
                    m_currentIdx = st->a;
                    break;
                case SearchStepKind::NotFound:
                    m_isNotFound = true;
                    break;
            }
            ++m_lastAppliedIndex;
        }
    }
}

void SearchingScreen::update(float dt, sf::Vector2f mouse) {
    (void)mouse;
    m_controller.update(dt);
    applyPendingSteps();
    if (m_controller.isPlaying()) m_visualTime += dt;
}

bool SearchingScreen::handleEvent(const sf::Event& event, sf::Vector2f mouse) {
    // Typing target
    if (m_isTypingTarget) {
        if (const auto* t = event.getIf<sf::Event::TextEntered>()) {
            if (t->unicode == 8) { // Backspace
                if (!m_targetInputStr.empty()) m_targetInputStr.pop_back();
            } else if (t->unicode >= '0' && t->unicode <= '9') {
                if (m_targetInputStr.length() < 5) m_targetInputStr += static_cast<char>(t->unicode);
            } else if (t->unicode == '-') {
                if (m_targetInputStr.empty()) m_targetInputStr += '-';
            }
            return true;
        }
        if (const auto* kp = event.getIf<sf::Event::KeyPressed>()) {
            if (kp->code == sf::Keyboard::Key::Enter) { m_isTypingTarget = false; return true; }
        }
    }

    if (const auto* mb = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mb->button == sf::Mouse::Button::Left) {
            m_isTypingTarget = m_targetInputRect.contains(mouse);
            if (m_isTypingTarget) return true;

            if (m_backBtn.contains(mouse)) {
                if (m_app) m_app->navigateTo(Section::Home);
                return true;
            }

            // Algorithm switch
            for (int i = 0; i < 2; ++i) {
                if (m_algoRects[i].contains(mouse)) {
                    m_algo = static_cast<SearchAlgorithms::Algorithm>(i);
                    resetSearch();
                    return true;
                }
            }

            if (m_randomBtn.contains(mouse)) {
                generateRandomArray(m_array.size());
                return true;
            }
            if (m_playBtn.contains(mouse)) {
                if (m_controller.totalSteps() == 0) prepareScript();
                m_controller.play();
                return true;
            }
            if (m_pauseBtn.contains(mouse)) {
                m_controller.pause();
                return true;
            }
             if (m_stepBtn.contains(mouse)) {
                stepOnce();
                return true;
            }
            if (m_resetBtn.contains(mouse)) {
                resetSearch();
                return true;
            }
            if (m_speedTrack.contains(mouse)) {
                float t = (mouse.x - m_speedTrack.position.x) / m_speedTrack.size.x;
                m_speedX = std::clamp(t, 0.f, 1.f);
                float logMin = std::log10(m_speedMin);
                float logMax = std::log10(m_speedMax);
                m_speed = static_cast<int>(std::pow(10.f, logMin + t * (logMax - logMin)));
                m_controller.setSpeed(static_cast<float>(m_speed));
                return true;
            }
        }
    }

    if (const auto* kp = event.getIf<sf::Event::KeyPressed>()) {
        if (kp->code == sf::Keyboard::Key::Escape) {
            if (m_app) m_app->navigateTo(Section::Home);
            return true;
        }
        if (kp->code == sf::Keyboard::Key::Space && !m_isTypingTarget) {
            if (m_controller.isPlaying()) m_controller.pause();
            else {
                if (m_controller.totalSteps() == 0) prepareScript();
                m_controller.play();
            }
            return true;
        }
        if (kp->code == sf::Keyboard::Key::Right && !m_isTypingTarget) {
            stepOnce();
            return true;
        }
    }
    return false;
}

void SearchingScreen::drawHeader(sf::RenderTarget& target) const {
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

    sf::Text title(f, "Searching Visualizer", Theme::Section);
    title.setFillColor(Theme::TextPrimary);
    title.setStyle(sf::Text::Bold);
    title.setPosition({side + 28.f, 24.f});
    target.draw(title);

    sf::Text sub(f, "Linear Search · Binary Search", Theme::Small);
    sub.setFillColor(Theme::TextSecondary);
    sub.setPosition({side + 28.f, 48.f});
    target.draw(sub);

    sf::RectangleShape backBg({m_backBtn.size.x, m_backBtn.size.y});
    backBg.setPosition(m_backBtn.position);
    backBg.setFillColor(m_backHovered ? Theme::CardHover : Theme::CardBg);
    backBg.setOutlineColor(Theme::Border);
    backBg.setOutlineThickness(1.f);
    target.draw(backBg);

    sf::Text backTxt(f, "< Back", Theme::Small);
    backTxt.setFillColor(m_backHovered ? Theme::Accent : Theme::TextSecondary);
    auto b = backTxt.getLocalBounds();
    backTxt.setPosition({
        m_backBtn.position.x + (m_backBtn.size.x - b.size.x) * 0.5f - b.position.x,
        m_backBtn.position.y + (m_backBtn.size.y - b.size.y) * 0.5f - b.position.y
    });
    target.draw(backTxt);
}

void SearchingScreen::drawControls(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();

    // Algo selector
    for (int i = 0; i < 2; ++i) {
        bool active = (static_cast<int>(m_algo) == i);
        auto& r = m_algoRects[i];
        sf::RectangleShape bg({r.size.x, r.size.y});
        bg.setPosition(r.position);
        bg.setFillColor(active ? Theme::AccentSoft : Theme::CardBg);
        bg.setOutlineColor(active ? Theme::Accent : Theme::Border);
        bg.setOutlineThickness(1.f);
        target.draw(bg);

        sf::Text t(f, SearchAlgorithms::info(static_cast<SearchAlgorithms::Algorithm>(i)).name, Theme::Small);
        t.setFillColor(active ? Theme::Accent : Theme::TextSecondary);
        auto b = t.getLocalBounds();
        t.setPosition({
            r.position.x + (r.size.x - b.size.x) * 0.5f - b.position.x,
            r.position.y + (r.size.y - b.size.y) * 0.5f - b.position.y
        });
        target.draw(t);
    }

    auto drawBtn = [&](const sf::FloatRect& r, const std::string& label, bool highlighted = false) {
        sf::RectangleShape bg({r.size.x, r.size.y});
        bg.setPosition(r.position);
        bg.setFillColor(highlighted ? Theme::Accent : Theme::CardBg);
        bg.setOutlineColor(highlighted ? Theme::Accent : Theme::Border);
        bg.setOutlineThickness(1.f);
        target.draw(bg);
        sf::Text t(f, label, Theme::Small);
        t.setFillColor(highlighted ? sf::Color::White : Theme::TextPrimary);
        auto b = t.getLocalBounds();
        t.setPosition({
            r.position.x + (r.size.x - b.size.x) * 0.5f - b.position.x,
            r.position.y + (r.size.y - b.size.y) * 0.5f - b.position.y
        });
        target.draw(t);
    };

    drawBtn(m_randomBtn, "Randomize");
    drawBtn(m_playBtn, m_controller.isPlaying() ? "Playing" : "Play", m_controller.isPlaying());
    drawBtn(m_pauseBtn, "Pause");
    drawBtn(m_stepBtn, "Step >");
    drawBtn(m_resetBtn, "Reset");

    // Target Input
    sf::RectangleShape tBg({m_targetInputRect.size.x, m_targetInputRect.size.y});
    tBg.setPosition(m_targetInputRect.position);
    tBg.setFillColor(Theme::CardBg);
    tBg.setOutlineColor(m_isTypingTarget ? Theme::Accent : Theme::Border);
    tBg.setOutlineThickness(1.f);
    target.draw(tBg);

    sf::Text tTitle(f, "Target:", Theme::Small);
    tTitle.setFillColor(Theme::TextMuted);
    tTitle.setPosition({m_targetInputRect.position.x - 50.f, m_targetInputRect.position.y + 6.f});
    target.draw(tTitle);

    sf::Text tVal(f, m_targetInputStr + (m_isTypingTarget ? "|" : ""), Theme::Small);
    tVal.setFillColor(Theme::TextPrimary);
    tVal.setPosition({m_targetInputRect.position.x + 10.f, m_targetInputRect.position.y + 6.f});
    target.draw(tVal);

    // Speed slider
    sf::RectangleShape track({m_speedTrack.size.x, 6.f});
    track.setPosition({m_speedTrack.position.x, m_speedTrack.position.y + 2.f});
    track.setFillColor(Theme::Border);
    target.draw(track);

    float tx = m_speedTrack.position.x + m_speedX * m_speedTrack.size.x;
    sf::CircleShape thumb(8.f);
    thumb.setOrigin({8.f, 8.f});
    thumb.setPosition({tx, m_speedTrack.position.y + 5.f});
    thumb.setFillColor(Theme::Accent);
    target.draw(thumb);

    sf::Text lbl(f, "Speed", Theme::Small);
    lbl.setFillColor(Theme::TextMuted);
    lbl.setPosition({m_speedTrack.position.x, m_speedTrack.position.y - 18.f});
    target.draw(lbl);
}

void SearchingScreen::drawLegend(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 24.f;
    const float panelTop = Theme::HeaderHeight + 84.f + 34.f + 80.f;
    
    // Draw legend text above the visualizer
    float x = side + pad;
    float y = panelTop - 24.f;

    auto legendItem = [&](sf::Color c, const std::string& label) {
        sf::RectangleShape box({12.f, 12.f});
        box.setPosition({x, y + 1.f});
        box.setFillColor(c);
        target.draw(box);
        
        sf::Text t(f, label, Theme::Small);
        t.setFillColor(Theme::TextSecondary);
        t.setPosition({x + 18.f, y});
        target.draw(t);
        
        x += t.getLocalBounds().size.x + 40.f;
    };

    legendItem(Theme::Accent, "Default");
    legendItem(sf::Color(255, 210, 90), "Current / Mid");
    legendItem(sf::Color(100, 100, 120), "Eliminated");
    legendItem(sf::Color(120, 220, 160), "Found");
}

void SearchingScreen::drawVisualizer(sf::RenderTarget& target) const {
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 24.f;
    const float W = static_cast<float>(m_viewport.x);
    const float H = static_cast<float>(m_viewport.y);
    const float panelTop = Theme::HeaderHeight + 84.f + 34.f + 80.f;
    const float availW = W - side - pad * 2.f;
    const float availH = H - panelTop - pad;
    const float leftW = availW * 0.66f;

    sf::FloatRect vizRect{{side + pad, panelTop}, {leftW, availH}};
    
    sf::RectangleShape bg({vizRect.size.x, vizRect.size.y});
    bg.setPosition(vizRect.position);
    bg.setFillColor(Theme::CardBg);
    bg.setOutlineColor(Theme::Border);
    bg.setOutlineThickness(1.f);
    target.draw(bg);

    if (m_array.empty()) return;
    const sf::Font& f = m_assets->font();

    const float innerPad = 20.f;
    const float areaW = vizRect.size.x - innerPad * 2.f;
    const float areaH = vizRect.size.y - innerPad * 2.f - 40.f; // Room for indices
    const float baseY = vizRect.position.y + innerPad + areaH;

    const size_t n = m_array.size();
    const float slotW = areaW / static_cast<float>(n);
    float boxW = slotW * 0.8f;
    if (boxW > 60.f) boxW = 60.f;

    int maxVal = 1;
    for (int v : m_array) if (v > maxVal) maxVal = v;

    for (size_t i = 0; i < n; ++i) {
        float h = areaH * 0.8f * (static_cast<float>(m_array[i]) / static_cast<float>(maxVal));
        if (h < 10.f) h = 10.f;
        float x = vizRect.position.x + innerPad + static_cast<float>(i) * slotW + (slotW - boxW) * 0.5f;
        float y = baseY - h;

        sf::Color c = Theme::Accent;
        bool eliminated = false;
        if (m_low != -1 && m_high != -1) {
            if (static_cast<int>(i) < m_low || static_cast<int>(i) > m_high) eliminated = true;
        }

        if (eliminated)                                    c = sf::Color(50, 60, 80);
        else if (m_isNotFound)                             c = sf::Color(150, 50, 50);
        else if (static_cast<int>(i) == m_foundIdx)        c = sf::Color(120, 220, 160);
        else if (static_cast<int>(i) == m_currentIdx)      c = sf::Color(255, 120, 90);
        else if (static_cast<int>(i) == m_mid)             c = sf::Color(190, 140, 255);
        else if (static_cast<int>(i) == m_target)          c = sf::Color(255, 210, 90); // Highlight target val if in array

        sf::RectangleShape box({boxW, h});
        box.setPosition({x, y});
        box.setFillColor(c);
        target.draw(box);

        // Value
        if (boxW > 20.f) {
            sf::Text val(f, std::to_string(m_array[i]), Theme::Small);
            val.setFillColor(Theme::TextPrimary);
            auto b = val.getLocalBounds();
            val.setPosition({x + (boxW - b.size.x) * 0.5f - b.position.x, y - 20.f});
            target.draw(val);
        }

        // Index
        sf::Text idxT(f, std::to_string(i), 10);
        idxT.setFillColor(Theme::TextMuted);
        auto b = idxT.getLocalBounds();
        idxT.setPosition({x + (boxW - b.size.x) * 0.5f - b.position.x, baseY + 6.f});
        target.draw(idxT);
    }
}

void SearchingScreen::drawStatsPanel(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 24.f;
    const float W = static_cast<float>(m_viewport.x);
    const float H = static_cast<float>(m_viewport.y);
    const float panelTop = Theme::HeaderHeight + 84.f + 34.f + 80.f;
    const float availW = W - side - pad * 2.f;
    const float availH = H - panelTop - pad;
    const float leftW = availW * 0.66f;

    sf::FloatRect statsRect{{side + pad + leftW + 20.f, panelTop}, {availW - leftW - 20.f, availH * 0.38f}};
    sf::RectangleShape bg({statsRect.size.x, statsRect.size.y});
    bg.setPosition(statsRect.position);
    bg.setFillColor(Theme::CardBg);
    bg.setOutlineColor(Theme::Border);
    bg.setOutlineThickness(1.f);
    target.draw(bg);

    auto& s = m_controller.stats();
    float x = statsRect.position.x + 16.f;
    float y = statsRect.position.y + 14.f;

    sf::Text h(f, "Statistics", Theme::Body);
    h.setFillColor(Theme::TextMuted);
    h.setPosition({x, y});
    target.draw(h);
    y += 26.f;

    auto row = [&](const std::string& k, const std::string& v, sf::Color c = Theme::TextPrimary) {
        sf::Text kt(f, k, Theme::Small);
        kt.setFillColor(Theme::TextSecondary);
        kt.setPosition({x, y});
        target.draw(kt);
        sf::Text vt(f, v, Theme::Small);
        vt.setFillColor(c);
        vt.setPosition({statsRect.position.x + statsRect.size.x - 16.f - vt.getLocalBounds().size.x, y});
        target.draw(vt);
        y += 20.f;
    };

    row("Comparisons:", std::to_string(s.comparisons));
    
    std::string currentState = "Searching...";
    sf::Color stateColor = sf::Color(255, 210, 90);
    if (m_foundIdx != -1) { currentState = "Found at " + std::to_string(m_foundIdx); stateColor = sf::Color(120, 220, 160); }
    else if (m_isNotFound) { currentState = "Not Found"; stateColor = sf::Color(255, 120, 90); }
    
    row("Status:", currentState, stateColor);
    row("Steps:", std::to_string(s.stepsDone) + " / " + std::to_string(s.stepsTotal));
    row("Elapsed:", std::to_string(m_visualTime).substr(0, 5) + " s");
}

void SearchingScreen::drawInfoPanel(sf::RenderTarget& target) const {
    if (!m_assets) return;
    const sf::Font& f = m_assets->font();
    const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
    const float pad = 24.f;
    const float W = static_cast<float>(m_viewport.x);
    const float H = static_cast<float>(m_viewport.y);
    const float panelTop = Theme::HeaderHeight + 84.f + 34.f + 80.f;
    const float availW = W - side - pad * 2.f;
    const float availH = H - panelTop - pad;
    const float leftW = availW * 0.66f;

    m_infoRect = sf::FloatRect{
        {side + pad + leftW + 20.f, panelTop + availH * 0.38f + 12.f},
        {availW - leftW - 20.f, availH * 0.62f - 12.f}};

    sf::RectangleShape bg({m_infoRect.size.x, m_infoRect.size.y});
    bg.setPosition(m_infoRect.position);
    bg.setFillColor(Theme::CardBg);
    bg.setOutlineColor(Theme::Border);
    bg.setOutlineThickness(1.f);
    target.draw(bg);

    auto& info = SearchAlgorithms::info(m_algo);
    const float innerX = m_infoRect.position.x + 16.f;
    const float innerY = m_infoRect.position.y + 14.f;
    const float maxW   = m_infoRect.size.x - 32.f;

    const float visibleTop    = m_infoRect.position.y + 4.f;
    const float visibleBottom = m_infoRect.position.y + m_infoRect.size.y - 4.f;

    float y = innerY - m_infoScroll;

    auto tryDraw = [&](const sf::Text& t, float lineY) {
        if (lineY + 20.f < visibleTop || lineY > visibleBottom) return;
        target.draw(t);
    };

    sf::Text title(f, info.name, Theme::Body);
    title.setFillColor(Theme::TextPrimary);
    title.setStyle(sf::Text::Bold);
    title.setPosition({innerX, y});
    tryDraw(title, y);
    y += 24.f;

    // Explanation
    {
        std::istringstream iss(info.explanation);
        std::string word, line;
        while (iss >> word) {
            std::string test = line.empty() ? word : line + " " + word;
            sf::Text probe(f, test, Theme::Small);
            if (probe.getLocalBounds().size.x > maxW && !line.empty()) {
                sf::Text t(f, line, Theme::Small);
                t.setFillColor(Theme::TextSecondary);
                t.setPosition({innerX, y});
                tryDraw(t, y);
                y += 18.f;
                line = word;
            } else {
                line = test;
            }
        }
        if (!line.empty()) {
            sf::Text t(f, line, Theme::Small);
            t.setFillColor(Theme::TextSecondary);
            t.setPosition({innerX, y});
            tryDraw(t, y);
            y += 18.f;
        }
    }
    y += 6.f;

    auto complexRow = [&](const char* k, const char* v) {
        sf::Text kt(f, k, Theme::Small);
        kt.setFillColor(Theme::TextMuted);
        kt.setPosition({innerX, y});
        tryDraw(kt, y);
        sf::Text vt(f, v, Theme::Small);
        vt.setFillColor(Theme::TextPrimary);
        vt.setPosition({innerX + 100.f, y});
        tryDraw(vt, y);
        y += 18.f;
    };
    complexRow("Best:",      info.best);
    complexRow("Average:",   info.average);
    complexRow("Worst:",     info.worst);
    complexRow("Space:",     info.space);

    y += 6.f;
    if (m_algo == SearchAlgorithms::Algorithm::Binary) {
        sf::Text note(f, "* Requires sorted array", Theme::Small);
        note.setFillColor(sf::Color(255, 180, 100));
        note.setPosition({innerX, y});
        tryDraw(note, y);
        y += 18.f;
    }

    
}

void SearchingScreen::draw(sf::RenderTarget& target) const {
    drawHeader(target);
    drawControls(target);
    drawLegend(target);
    drawVisualizer(target);
    drawStatsPanel(target);
    drawInfoPanel(target);

    // Completion overlay
    if (m_controller.isFinished() && m_assets) {
        const sf::Font& f = m_assets->font();
        const float side = m_app ? m_app->sidebarWidth() : Theme::SidebarWidth;
        const float pad = 24.f;
        const float panelTop = Theme::HeaderHeight + 84.f + 34.f + 80.f;
        const float availW = static_cast<float>(m_viewport.x) - side - pad * 2.f;
        const float leftW = availW * 0.66f;

        sf::RectangleShape overlay({leftW, 40.f});
        overlay.setPosition({side + pad, static_cast<float>(m_viewport.y) - 64.f});
        overlay.setFillColor(sf::Color(0, 0, 0, 180));
        target.draw(overlay);

        sf::Text done(f, m_foundIdx != -1 ? "Target Found!" : "Target Not Found", Theme::Body);
        done.setFillColor(m_foundIdx != -1 ? sf::Color(120, 220, 160) : sf::Color(255, 120, 90));
        auto b = done.getLocalBounds();
        done.setPosition({
            side + pad + (leftW - b.size.x) * 0.5f,
            static_cast<float>(m_viewport.y) - 56.f
        });
        target.draw(done);
    }
}