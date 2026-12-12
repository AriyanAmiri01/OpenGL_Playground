
#include <SFML/Window.hpp>
#include <glad/gl.h>

int main()
{
    // Request an OpenGL 4.1 Core context
    sf::ContextSettings settings;
    settings.majorVersion = 4;
    settings.minorVersion = 1;
    settings.attributeFlags = sf::ContextSettings::Core;

    // Create the window
    sf::Window window(
        sf::VideoMode({ 800, 600 }),
        "GrEngine - OpenGL",
        sf::Style::Default,
        sf::State::Windowed,
        settings
    );

    // Load OpenGL functions
    if (!gladLoadGL(reinterpret_cast<GLADloadfunc>(sf::Context::getFunction))){return -1;}

    // Set initial OpenGL viewport
    glViewport(0, 0, 800, 600);


    // Main application loop
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            const auto* resized = event->getIf<sf::Event::Resized>();
            if (resized)
            {
                glViewport(0, 0, static_cast<GLsizei>(resized->size.x), static_cast<GLsizei>(resized->size.y));
            }


        }

        // Clear the screen
        glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Display the rendered frame
        window.display();
    }

    return 0;
}
