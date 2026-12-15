#include "MyGraphics/windowManager.h"



windowManager::windowManager()
{
    // Request an OpenGL 4.1 Core context
    sf::ContextSettings settings;
    settings.majorVersion = 4;
    settings.minorVersion = 1;
    settings.attributeFlags = sf::ContextSettings::Core;

    // Create the window
    window = make_unique<sf::Window>(
        sf::VideoMode({ 800, 600 }),
        "GrEngine - OpenGL",
        sf::Style::Default,
        sf::State::Windowed,
        settings
    );
}

const sf::Window& windowManager::GetWindow() const {
    return *window;
}
sf::Window& windowManager::GetWindow()
{
    return *window;
}
