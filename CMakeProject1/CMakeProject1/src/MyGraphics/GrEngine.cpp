
#include "MyGraphics/GrEngine.h"





grEngine::grEngine() {
    // Activate OpenGL context
    windowManager.GetWindow().setActive(true);

    // Initialize GLAD
    if (!gladLoadGL(reinterpret_cast<GLADloadfunc>(sf::Context::getFunction)))
    {
        throw std::runtime_error("Failed to initialize GLAD");
    }

    // Initial viewport
    glViewport(0, 0, 800, 600);
    glEnable(GL_DEPTH_TEST);


    MeshData meshData = GeoFactory::CreateCube(1.0f);
    const glm::vec3 colors[] =
    {
        {1.0f, 0.0f, 0.0f}, // Front: Red
        {0.0f, 1.0f, 0.0f}, // Back: Green
        {0.0f, 0.0f, 1.0f}, // Left: Blue
        {1.0f, 1.0f, 0.0f}, // Right: Yellow
        {1.0f, 0.0f, 1.0f}, // Top: Magenta
        {0.0f, 1.0f, 1.0f}  // Bottom: Cyan
    };
    for (size_t i = 0; i < meshData.vertices.size(); ++i)
    {
        meshData.vertices[i].color = colors[i / 4];
    }
    testMesh = std::make_unique<Mesh>(meshData);

    transform1.rotation = { 0.0f, 45.0f, 45.0f };


    shaderProgram = shaderManager.createShaderProgram("vertex_shader.glsl", "fragment_shader.glsl");
    if (shaderProgram == 0)
    {
        EXCEPT_FREE("Failed to make shader program");
    }


    modelLocation = glGetUniformLocation(shaderProgram, "model");
}

grEngine::~grEngine()
{
    windowManager.GetWindow().setActive(true);

    glDeleteProgram(shaderProgram);
}

void grEngine::Run()
{
    sf::Window& window = windowManager.GetWindow();

    while (window.isOpen())
    {
        HandleEvents();
        Render();

        window.display();
    }

}

void grEngine::HandleEvents()
{
    sf::Window& window = windowManager.GetWindow();

    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            window.close();
        }

        // Window resize handling
        const auto* resized = event->getIf<sf::Event::Resized>();
        if (resized)
        {
            glViewport(0, 0, static_cast<GLsizei>(resized->size.x), static_cast<GLsizei>(resized->size.y));
        }


    }

}

void grEngine::Render()
{
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(shaderProgram);
    

    glm::mat4 model = transform1.GetModelMatrix();
    glUniformMatrix4fv(
        modelLocation,
        1,
        GL_FALSE,
        glm::value_ptr(model)
    );

    testMesh->Draw();
   

}