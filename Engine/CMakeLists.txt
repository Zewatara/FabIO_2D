add_library(Engine STATIC
    src/Engine.cpp
    src/Graphics/Window.cpp
    src/Graphics/Renderer.cpp
    src/Graphics/Animation.cpp
    src/Core/Runtime.cpp
    src/EntryPoint.cpp
    src/Engine/Console.cpp
    src/Core/Level.cpp
    src/Types/Object.cpp
    src/Types/Actor.cpp
    src/Graphics/Image.cpp
)
add_library(Engine::Engine ALIAS Engine)

# Public include dir: games write #include <Engine/Engine.h>
target_include_directories(Engine PUBLIC include)

# PUBLIC so anything linking Engine also gets SDL3, GL, Box2D and GLM
target_link_libraries(Engine
    PUBLIC
        SDL3::SDL3
        glad
        OpenGL::GL
        box2d
        glm::glm
        nlohmann_json::nlohmann_json
)

set(ENGINE_SHADER_DIR "${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/shaders"
    CACHE INTERNAL "Engine shader directory"
)

if(MSVC)
    target_compile_options(Engine PRIVATE /W4)
else()
    target_compile_options(Engine PRIVATE -Wall -Wextra)
endif()