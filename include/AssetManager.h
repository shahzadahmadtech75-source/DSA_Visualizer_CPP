#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <unordered_map>
#include <vector>

// Centralized resource management. Never throws on missing font;
// falls back gracefully so the app always runs.
class AssetManager {
public:
    AssetManager();

    // Returns a valid font reference. If no font file was found,
    // returns a fallback font that still works (empty glyphs on some
    // setups — but the app will not crash).
    const sf::Font& font() const { return m_font; }
    bool hasRealFont() const { return m_realFont; }

    // Textures (unused in Phase 1, ready for future phases)
    const sf::Texture* texture(const std::string& id) const;
    void loadTexture(const std::string& id, const std::string& path);

private:
    sf::Font  m_font;
    bool      m_realFont = false;
    std::unordered_map<std::string, sf::Texture> m_textures;

    void tryLoadFont();
};