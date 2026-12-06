#pragma once
#include <SFML/Graphics.hpp>
#include <memory>

class App;
class AssetManager;

// Base class for every screen. Screens receive input and draw themselves.
// They never own the window; App does.
class Screen {
public:
    virtual ~Screen() = default;

    // Called when this screen becomes active.
    virtual void onEnter() {}

    // Called on every frame with the current mouse position.
    virtual void update(float dt, sf::Vector2f mouse) = 0;

    // Called when the window is resized.
    virtual void onResize(sf::Vector2u size) = 0;

    // Draw everything (SFML 3: takes RenderTarget&).
    virtual void draw(sf::RenderTarget& target) const = 0;

    // Event handling. Return true if handled.
    virtual bool handleEvent(const sf::Event& event, sf::Vector2f mouse) = 0;

protected:
    Screen() = default;
    App* m_app = nullptr;             // optional link back to app
    const AssetManager* m_assets = nullptr;
    sf::Vector2u m_viewport{1280, 800};

public:
    void bind(App* app, const AssetManager* assets) {
        m_app = app; m_assets = assets;
    }
};