#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <map>

// Centralized Configuration Manager (Singleton)
class SettingsManager {
public:
    static SettingsManager& getInstance();

    void load();
    void save() const;
    void resetToDefaults();

    // --- Appearance ---
    bool darkTheme = true;
    int accentColorIdx = 0; // 0=Blue, 1=Green, 2=Purple, 3=Red
    int uiScale = 2;        // 0=80%, 1=90%, 2=100%, 3=110%, 4=120%
    
    // --- Animation ---
    float defaultSpeed = 40.f;
    bool autoPlay = false;

    // --- Visualization ---
    int defaultArraySize = 30;
    int defaultGraphSize = 6;
    bool showStatistics = true;
    bool showComplexity = true;

    // --- Application ---
    bool confirmClear = true;
    bool startMaximized = false;

    // Helpers
    sf::Color getAccentColor() const;
    float getScaleFactor() const;
    void applyTheme(); // Updates UITheme dynamically if needed

private:
    SettingsManager() = default;
    std::string getFilePath() const;
};