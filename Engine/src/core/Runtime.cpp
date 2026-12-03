#include <Engine/Runtime.h>
#include <Engine.h>
//#include <SDL3/SDL.h>

#include <Graphics/Renderer.h> 
#include <Graphics/Animation.h> // teste animacao (ajusta o caminho p/ onde puseste o Animation.h)

#include "SDL3/SDL_timer.h" // temporario

namespace Engine
{
    Runtime::Runtime(const EngineConfig& params)
        : mainWindow{ params.window }
    {
    }

    int Runtime::Run()
    {
        mainConsole.System("Engine runtime running...");

        // temporario (so pra testes)
        
        Renderer renderer;   // temporario (so pra testes)
        
        renderer.SetView(static_cast<float>(mainWindow.width()), // testes
                         static_cast<float>(mainWindow.height())); // Usa o tamanho da window como tamanho do mundo
        // dps vou adicionar um sistema q n depende da janela, e tambem adicionar algo como uma camera.
        // e fazer com q o ponto 0,0 seija o ponto central de onde a camera ta a olhar.
        
     // animation test
        AnimatedSprite ship;
        ship.SetSheet("assets/Ship1.bmp", 7, 1);
        ship.sprite.position = glm::vec2{ 500.0f, 500.0f };
        ship.sprite.size = glm::vec2{ 128.0f, 128.0f };
        
        ship.AddClip("fly", AnimationClip{ 0, 7, 8.0f, true }); // startFrame (0-based), frameCount, fps, loop
        ship.Play("fly");
        // teste animacao
        
        Uint64 last = SDL_GetPerformanceCounter();
        const double freq = static_cast<double>(SDL_GetPerformanceFrequency());
        
        Level level;
        constexpr float fixedDelta{ 1.0f / 60.0f };
        constexpr float maxFrameTime{ 0.25f };
        float accumulator{ 0.0f };
        
        while (!mainWindow.shouldClose() && !quitRequested)
        {
            const Uint64 now = SDL_GetPerformanceCounter();
            Time.delta = static_cast<float>(static_cast<double>(now - last) / freq);
            Time.elapsed += Time.delta;
            Time.frame++;
            last = now;

            mainWindow.pollEvents();
            
            accumulator += std::min(Time.delta, maxFrameTime);
 
            while (accumulator >= fixedDelta)
            {
                level.LevelFixedUpdate(fixedDelta);
                accumulator -= fixedDelta;
            }
            
            level.LevelUpdate(Time.elapsed);
            
            ship.Update(Time.delta); // temporario: mais tarde é o level que chama isto em cada animation clip
            
            // Renderer Tests
            renderer.Clear();
            
            renderer.Render(ship.sprite);

            // Renderer Tests
            
            mainWindow.swapBuffers();
        }

        return 0;
    }
}