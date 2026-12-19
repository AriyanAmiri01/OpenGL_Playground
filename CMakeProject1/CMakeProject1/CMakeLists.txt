

# Get every source file of mine
file(GLOB_RECURSE SOURCES
    CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

# Get every header file of mine
file(GLOB_RECURSE HEADERS
    CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.h"
)

# Create executable
add_executable(Main
    ${SOURCES}
    ${HEADERS}
    "${CMAKE_CURRENT_SOURCE_DIR}/Main.cpp"
)
# Require C++20
target_compile_features(Main PRIVATE cxx_std_20)

# Link dependencies
target_link_libraries(Main
    PRIVATE
        SFML::Window
        SFML::System
        SFML::Graphics
        glad_gl_core_41
        glm::glm
        ImGui-SFML::ImGui-SFML
        assimp
)


# Copy shader files into the build directory
configure_file(shader/vertex_shader.glsl vertex_shader.glsl COPYONLY)
configure_file(shader/fragment_shader.glsl fragment_shader.glsl COPYONLY)


target_include_directories(Main PRIVATE
   ${CMAKE_CURRENT_SOURCE_DIR}/include
)