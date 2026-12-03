#include "Ship.h"

#include <glm/glm.hpp>

#include "SDL3/SDL_keyboard.h"
#include "SDL3/SDL_scancode.h"

void Ship::OnGameStart()
{
    AddAnimation("fly", Engine::AnimationClip{ 0, 7, 8.0f, true });
    PlayAnimation("fly");
}

void Ship::Update(float deltaTime)
{
    const bool* keys{ SDL_GetKeyboardState(nullptr) };

    glm::vec2 direction{ 0.0f, 0.0f };
    if (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP])    direction.y += 1.0f;
    if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN])  direction.y -= 1.0f;
    if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT]) direction.x += 1.0f;
    if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT])  direction.x -= 1.0f;

    if (direction != glm::vec2{ 0.0f, 0.0f })
    {
        direction = glm::normalize(direction);

        x += direction.x * speed * deltaTime;
        y += direction.y * speed * deltaTime;
    }
}