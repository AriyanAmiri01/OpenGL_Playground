
#include "MyGraphics/GrEngine.h"



void DrawTransformInspector(Transform& transform)
{
    ImGui::Begin("Transform");

    ImGui::DragFloat3(
        "Position",
        &transform.position.x,
        0.1f
    );

    ImGui::DragFloat3(
        "Rotation",
        &transform.rotation.x,
        0.1f
    );

    ImGui::DragFloat3(
        "Scale",
        &transform.scale.x,
        0.01f
    );

    ImGui::End();
}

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


    // Imgui initialization
    if (!ImGui::SFML::Init(windowManager.GetWindow(),sf::Vector2f(800.0f, 600.0f)))
    {
        ImGui::SFML::Shutdown(windowManager.GetWindow());
        EXCEPT_FREE("Failed to initialize ImGui-SFML");
    }

}

grEngine::~grEngine()
{
    windowManager.GetWindow().setActive(true);
    ImGui::SFML::Shutdown(windowManager.GetWindow());
    glDeleteProgram(shaderProgram);
}

void grEngine::Run()
{
    sf::Window& window = windowManager.GetWindow();
    sf::Clock deltaClock;

    while (window.isOpen())
    {
        HandleEvents();

        const sf::Vector2u windowSize = window.getSize();

        // Start a new ImGui frame
        ImGui::SFML::Update(
            sf::Mouse::getPosition(window),
            sf::Vector2f(
                static_cast<float>(windowSize.x),
                static_cast<float>(windowSize.y)
            ),
            deltaClock.restart()
        );

        // Build ImGui interface
        ImGui::ShowDemoWindow();

        // Render your existing OpenGL scene
        Render();

        // Prepare the legacy OpenGL state required by ImGui-SFML.
        GLint previousProgram = 0;
        GLint previousVAO = 0;
        GLint previousArrayBuffer = 0;
        GLint previousDefaultEBO = 0;

        glGetIntegerv(GL_CURRENT_PROGRAM, &previousProgram);
        glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &previousVAO);
        glGetIntegerv(GL_ARRAY_BUFFER_BINDING, &previousArrayBuffer);

        // Use the default VAO for ImGui's client-side vertex arrays.
        glBindVertexArray(0);

        glGetIntegerv(
            GL_ELEMENT_ARRAY_BUFFER_BINDING,
            &previousDefaultEBO
        );

        glBindBuffer(GL_ARRAY_BUFFER, 0);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
        glUseProgram(0);



        // Imgui Stuffs
        DrawTransformInspector(transform1);



        // Render ImGui over the OpenGL scene

        ImGui::SFML::Render();

        // Restore the engine's OpenGL state
        glBindBuffer(
            GL_ELEMENT_ARRAY_BUFFER,
            previousDefaultEBO
        );

        glBindVertexArray(previousVAO);
        glBindBuffer(GL_ARRAY_BUFFER, previousArrayBuffer);
        glUseProgram(previousProgram);




        window.display();
    }
}


void grEngine::HandleEvents()
{
    sf::Window& window = windowManager.GetWindow();

    while (const std::optional event = window.pollEvent())
    {
        // Forwarding events to InGui
        ImGui::SFML::ProcessEvent(window, *event);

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