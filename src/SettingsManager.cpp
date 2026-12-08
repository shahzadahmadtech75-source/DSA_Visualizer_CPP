#include "SettingsManager.h"
#include "UITheme.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <filesystem>

SettingsManager& SettingsManager::getInstance() {
    static SettingsManager instance;
    return instance;
}

std::string SettingsManager::getFilePath() const {
    // Save next to the executable
    return "algovision_config.ini";
}

void SettingsManager::load() {
    std::ifstream file(getFilePath());
    if (!file.is_open()) {
        resetToDefaults();
        save();
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream is_line(line);
        std::string key, value;
        if (std::getline(is_line, key, '=') && std::getline(is_line, value)) {
            try {
                if (key == "darkTheme") darkTheme = std::stoi(value);
                else if (key == "accentColorIdx") accentColorIdx = std::stoi(value);
                else if (key == "uiScale") uiScale = std::stoi(value);
                else if (key == "defaultSpeed") defaultSpeed = std::stof(value);
                else if (key == "autoPlay") autoPlay = std::stoi(value);
                else if (key == "defaultArraySize") defaultArraySize = std::stoi(value);
                else if (key == "defaultGraphSize") defaultGraphSize = std::stoi(value);
                else if (key == "showStatistics") showStatistics = std::stoi(value);
                else if (key == "showComplexity") showComplexity = std::stoi(value);
                else if (key == "confirmClear") confirmClear = std::stoi(value);
                else if (key == "startMaximized") startMaximized = std::stoi(value);
            } catch (...) {
                // Ignore corrupted lines and keep default
            }
        }
    }
}

void SettingsManager::save() const {
    std::ofstream file(getFilePath());
    if (!file.is_open()) return;

    file << "darkTheme=" << darkTheme << "\n";
    file << "accentColorIdx=" << accentColorIdx << "\n";
    file << "uiScale=" << uiScale << "\n";
    file << "defaultSpeed=" << defaultSpeed << "\n";
    file << "autoPlay=" << autoPlay << "\n";
    file << "defaultArraySize=" << defaultArraySize << "\n";
    file << "defaultGraphSize=" << defaultGraphSize << "\n";
    file << "showStatistics=" << showStatistics << "\n";
    file << "showComplexity=" << showComplexity << "\n";
    file << "confirmClear=" << confirmClear << "\n";
    file << "startMaximized=" << startMaximized << "\n";
}

void SettingsManager::resetToDefaults() {
    darkTheme = true;
    accentColorIdx = 0;
    uiScale = 2;
    defaultSpeed = 40.f;
    autoPlay = false;
    defaultArraySize = 30;
    defaultGraphSize = 6;
    showStatistics = true;
    showComplexity = true;
    confirmClear = true;
    startMaximized = false;
}

sf::Color SettingsManager::getAccentColor() const {
    switch (accentColorIdx) {
        case 1: return sf::Color(120, 220, 160); // Green
        case 2: return sf::Color(180, 140, 255); // Purple
        case 3: return sf::Color(255, 100, 120); // Red
        default: return sf::Color(86, 156, 255); // Blue
    }
}

float SettingsManager::getScaleFactor() const {
    switch (uiScale) {
        case 0: return 0.8f;
        case 1: return 0.9f;
        case 2: return 1.0f;
        case 3: return 1.1f;
        case 4: return 1.2f;
        default: return 1.0f;
    }
}

void SettingsManager::applyTheme() {
    // Update the Theme namespace dynamically
    if (darkTheme) {
        Theme::BgDark = sf::Color(13, 18, 32);
        Theme::SidebarBg = sf::Color(20, 27, 45);
        Theme::CardBg = sf::Color(26, 35, 56);
        Theme::CardHover = sf::Color(34, 46, 72);
        Theme::HeaderBg = sf::Color(18, 24, 40);
        Theme::Border = sf::Color(44, 58, 88);
        Theme::TextPrimary = sf::Color(230, 236, 248);
        Theme::TextSecondary = sf::Color(150, 162, 186);
        Theme::TextMuted = sf::Color(104, 116, 140);
    } else {
        // Light Theme
        Theme::BgDark = sf::Color(240, 245, 255);
        Theme::SidebarBg = sf::Color(225, 230, 240);
        Theme::CardBg = sf::Color(255, 255, 255);
        Theme::CardHover = sf::Color(240, 245, 255);
        Theme::HeaderBg = sf::Color(235, 240, 250);
        Theme::Border = sf::Color(180, 190, 205);
        Theme::TextPrimary = sf::Color(30, 40, 60);
        Theme::TextSecondary = sf::Color(80, 90, 110);
        Theme::TextMuted = sf::Color(120, 130, 150);
    }
    
    // Apply Accent Color
    Theme::Accent = getAccentColor();
    Theme::AccentSoft = sf::Color(Theme::Accent.r, Theme::Accent.g, Theme::Accent.b, 40);
}