#include "AssetManager.h"
#include <filesystem>
#include <iostream>

namespace fs = std::filesystem;

AssetManager::AssetManager() {
    tryLoadFont();
    if (!m_realFont) {
        std::cerr << "[AlgoVision] WARNING: No usable TTF font found.\n"
                     "Place a font at assets/fonts/main.ttf (e.g. DejaVuSans.ttf)\n"
                     "Text may not render until you do.\n";
    }
}

void AssetManager::tryLoadFont() {
    // Search common locations relative to CWD and executable.
    std::vector<std::string> candidates = {
        "assets/fonts/main.ttf",
        "assets/fonts/Montserrat-Regular.ttf",
        "assets/fonts/Inter-Regular.ttf",
        "assets/fonts/DejaVuSans.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/calibri.ttf",
    };
    for (const auto& p : candidates) {
        std::error_code ec;
        if (fs::exists(p, ec)) {
            if (m_font.openFromFile(p)) {
                m_realFont = true;
                return;
            }
        }
    }
}

const sf::Texture* AssetManager::texture(const std::string& id) const {
    auto it = m_textures.find(id);
    return (it == m_textures.end()) ? nullptr : &it->second;
}

void AssetManager::loadTexture(const std::string& id, const std::string& path) {
    sf::Texture tex;
    if (tex.loadFromFile(path))
        m_textures[id] = std::move(tex);
}