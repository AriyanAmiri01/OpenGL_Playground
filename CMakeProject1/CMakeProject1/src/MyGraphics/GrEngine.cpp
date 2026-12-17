
#include "MyGraphics/GrEngine.h"



std::string loadShaderSource(const std::string& filePath)
{
    std::ifstream file(filePath);

    if (!file.is_open())
    {
        std::cerr << "Failed to open shader: " << filePath << '\n';
        return "";
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}
GLuint compileShader(GLenum type, const std::string& source)
{
    // Create a shader object
    GLuint shader = glCreateShader(type);

    // Provide the shader source code
    const char* sourceCode = source.c_str();
    glShaderSource(shader, 1, &sourceCode, nullptr);

    // Compile the shader
    glCompileShader(shader);

    // Check compilation status
    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success)
    {
        char infoLog[512];

        glGetShaderInfoLog(shader, 512, nullptr, infoLog);

        std::cerr << "Shader compilation failed:\n"
            << infoLog << '\n';

        glDeleteShader(shader);
        return 0;
    }

    return shader;
}
GLuint createShaderProgram(const std::string& vertexPath,const std::string& fragmentPath)
{
    // Load shader source code
    std::string vertexSource = loadShaderSource(vertexPath);
    std::string fragmentSource = loadShaderSource(fragmentPath);

    if (vertexSource.empty() || fragmentSource.empty())
        return 0;

    // Compile shaders
    GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
    GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);

    if (vertexShader == 0 || fragmentShader == 0)
    {
        if (vertexShader != 0)
            glDeleteShader(vertexShader);

        if (fragmentShader != 0)
            glDeleteShader(fragmentShader);

        return 0;
    }

    // Create the shader program
    GLuint program = glCreateProgram();

    // Attach shaders to the program
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);

    // Link the program
    glLinkProgram(program);

    // Check linking status
    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (!success)
    {
        char infoLog[512];

        glGetProgramInfoLog(program, 512, nullptr, infoLog);

        std::cerr << "Shader linking failed:\n"
            << infoLog << '\n';

        glDeleteProgram(program);
        program = 0;
    }

    // Shaders are no longer needed after linking
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return program;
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

    // Create shader program
    shaderProgram = createShaderProgram(
        "vertex_shader.glsl",
        "fragment_shader.glsl"
    );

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