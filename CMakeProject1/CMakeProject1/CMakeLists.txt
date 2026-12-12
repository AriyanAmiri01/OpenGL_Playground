# Define the application executable
add_executable(GrEngine
    "CMakeProject1.cpp"
    "CMakeProject1.h"
)

# Require C++20
target_compile_features(GrEngine PRIVATE cxx_std_20)

# Link SFML
target_link_libraries(GrEngine
    PRIVATE
        SFML::Window
        SFML::System
)
