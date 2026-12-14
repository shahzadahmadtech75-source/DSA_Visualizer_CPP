#include "SettingsManager.h"
#include "UITheme.h"
#include <fstream>
#include <sstream>
#include <unordered_map>

SettingsManager& SettingsManager::getInstance() {
    static SettingsManager instance;
    return instance;
}

std::string SettingsManager::getFilePath() const {
    return "algovision_config.ini";
}

int   SettingsManager::clampInt(int v, int lo, int hi) const     { return v < lo ? lo : (v > hi ? hi : v); }
float SettingsManager::clampFloat(float v, float lo, float hi) const { return v < lo ? lo : (v > hi ? hi : v); }

void SettingsManager::load() {
    resetToDefaults();

    std::ifstream f(getFilePath());
    if (!f.is_open()) { save(); return; }

    std::unordered_map<std::string, std::string> kv;
    std::string line;
    while (std::getline(f, line)) {
        // strip CR (Windows line endings)
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty() || line[0] == '#') continue;
        auto eq = line.find('=');
        if (eq == std::string::npos) continue;
        kv[line.substr(0, eq)] = line.substr(eq + 1);
    }

    auto getInt = [&](const char* k, int def) {
        auto it = kv.find(k);
        if (it == kv.end()) return def;
        try { return std::stoi(it->second); } catch (...) { return def; }
    };
    auto getFloat = [&](const char* k, float def) {
        auto it = kv.find(k);
        if (it == kv.end()) return def;
        try { return std::stof(it->second); } catch (...) { return def; }
    };
    auto getBool = [&](const char* k, bool def) {
        auto it = kv.find(k);
        if (it == kv.end()) return def;
        try { return std::stoi(it->second) != 0; } catch (...) { return def; }
    };

    darkTheme        = getBool("darkTheme",        darkTheme);
    accentColorIdx   = clampInt(getInt("accentColorIdx", accentColorIdx), 0, 3);
    uiScale          = clampInt(getInt("uiScale",          uiScale),        0, 4);
    defaultSpeed     = clampFloat(getFloat("defaultSpeed", defaultSpeed), 5.f, 200.f);
    autoPlay         = getBool("autoPlay",         autoPlay);
    animationEffects = getBool("animationEffects", animationEffects);
    defaultArraySize = clampInt(getInt("defaultArraySize", defaultArraySize), 5, 100);
    defaultGraphSize = clampInt(getInt("defaultGraphSize", defaultGraphSize), 3, 15);
    showStatistics   = getBool("showStatistics",   showStatistics);
    showComplexity   = getBool("showComplexity",   showComplexity);
    showPseudocode   = getBool("showPseudocode",   showPseudocode);
    confirmClear     = getBool("confirmClear",     confirmClear);
    startMaximized   = getBool("startMaximized",   startMaximized);
    rememberWindow   = getBool("rememberWindow",   rememberWindow);
}

void SettingsManager::save() const {
    std::ofstream f(getFilePath());
    if (!f.is_open()) return;
    f << "# AlgoVision settings\n";
    f << "darkTheme="        << darkTheme        << "\n";
    f << "accentColorIdx="   << accentColorIdx   << "\n";
    f << "uiScale="          << uiScale          << "\n";
    f << "defaultSpeed="     << defaultSpeed     << "\n";
    f << "autoPlay="         << autoPlay         << "\n";
    f << "animationEffects=" << animationEffects << "\n";
    f << "defaultArraySize=" << defaultArraySize << "\n";
    f << "defaultGraphSize=" << defaultGraphSize << "\n";
    f << "showStatistics="   << showStatistics   << "\n";
    f << "showComplexity="   << showComplexity   << "\n";
    f << "showPseudocode="   << showPseudocode   << "\n";
    f << "confirmClear="     << confirmClear     << "\n";
    f << "startMaximized="   << startMaximized   << "\n";
    f << "rememberWindow="   << rememberWindow   << "\n";
}

void SettingsManager::resetToDefaults() {
    darkTheme        = true;
    accentColorIdx   = 0;
    uiScale          = 2;
    defaultSpeed     = 40.f;
    autoPlay         = false;
    animationEffects = true;
    defaultArraySize = 30;
    defaultGraphSize = 6;
    showStatistics   = true;
    showComplexity   = true;
    showPseudocode   = false;
    confirmClear     = true;
    startMaximized   = false;
    rememberWindow   = false;
}

sf::Color SettingsManager::getAccentColor() const {
    switch (accentColorIdx) {
        case 1:  return sf::Color(120, 220, 160);
        case 2:  return sf::Color(180, 140, 255);
        case 3:  return sf::Color(255, 100, 120);
        default: return sf::Color(86, 156, 255);
    }
}

float SettingsManager::getScaleFactor() const {
    switch (uiScale) {
        case 0:  return 0.8f;
        case 1:  return 0.9f;
        case 2:  return 1.0f;
        case 3:  return 1.1f;
        case 4:  return 1.2f;
        default: return 1.0f;
    }
}

void SettingsManager::applyTheme() {
    if (darkTheme) {
        Theme::BgDark        = sf::Color(13, 18, 32);
        Theme::SidebarBg     = sf::Color(20, 27, 45);
        Theme::CardBg        = sf::Color(26, 35, 56);
        Theme::CardHover     = sf::Color(34, 46, 72);
        Theme::HeaderBg      = sf::Color(18, 24, 40);
        Theme::Border        = sf::Color(44, 58, 88);
        Theme::BorderStrong  = sf::Color(60, 80, 120);
        Theme::TextPrimary   = sf::Color(230, 236, 248);
        Theme::TextSecondary = sf::Color(150, 162, 186);
        Theme::TextMuted     = sf::Color(104, 116, 140);
    } else {
        Theme::BgDark        = sf::Color(245, 247, 252);
        Theme::SidebarBg     = sf::Color(232, 236, 244);
        Theme::CardBg        = sf::Color(255, 255, 255);
        Theme::CardHover     = sf::Color(238, 242, 250);
        Theme::HeaderBg      = sf::Color(240, 244, 252);
        Theme::Border        = sf::Color(200, 208, 224);
        Theme::BorderStrong  = sf::Color(168, 178, 198);
        Theme::TextPrimary   = sf::Color(24, 32, 48);
        Theme::TextSecondary = sf::Color(70, 82, 102);
        Theme::TextMuted     = sf::Color(120, 130, 148);
    }
    Theme::Accent     = getAccentColor();
    Theme::AccentSoft = sf::Color(Theme::Accent.r, Theme::Accent.g, Theme::Accent.b, 40);
}