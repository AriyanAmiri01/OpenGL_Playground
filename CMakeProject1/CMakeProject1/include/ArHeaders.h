#pragma once

// Fuck Microsoft
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN


// External dependencies
#include <SFML/Window.hpp>
#include <glad/gl.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Imgui
#include <imgui.h>
#include <imgui-SFML.h>
#include <SFML/System/Clock.hpp>
#include <SFML/Window/Mouse.hpp>

// Standard Library
#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include <memory>
#include <array>
using namespace std;

// Assimp library.
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

// My dependencies
#include "MyExcept/Except_Free.h"
#include "MyGraphics/Structs.h"

// #include "MyGraphics/GrEngine.h"
