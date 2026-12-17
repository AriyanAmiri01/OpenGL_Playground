#include "MyGraphics/WindowManager.h"



WindowManager::WindowManager()
{
    // Request an OpenGL 4.1 Core context
    sf::ContextSettings settings;
    settings.depthBits = 24;
    settings.majorVersion = 4;
    settings.minorVersion = 1;
    settings.attributeFlags = sf::ContextSettings::Default;

    // Create the window
    window = make_unique<sf::Window>(
        sf::VideoMode({ 800, 600 }),
        "GrEngine - OpenGL",
        sf::Style::Default,
        sf::State::Windowed,
        settings
    );
}

const sf::Window& WindowManager::GetWindow() const {
    return *window;
}
sf::Window& WindowManager::GetWindow()
{
    return *window;
}
