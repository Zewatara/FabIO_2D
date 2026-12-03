#include <Engine/Runtime.h>
#include <Engine.h>
#include <Core/Level.h>
#include <Graphics/Renderer.h> 

#include "SDL3/SDL_timer.h"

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
        
        Renderer renderer; 
        
        renderer.SetView(static_cast<float>(mainWindow.width()), // testes
                         static_cast<float>(mainWindow.height())); // Usa o tamanho da window como tamanho do mundo
        // dps vou adicionar um sistema q n depende da janela, e tambem adicionar algo como uma camera.
        // e fazer com q o ponto 0,0 seija o ponto central de onde a camera ta a olhar.
        
        
        Uint64 last = SDL_GetPerformanceCounter();
        const double freq = static_cast<double>(SDL_GetPerformanceFrequency());
        
        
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
                mainLevel.LevelFixedUpdate(fixedDelta);
                accumulator -= fixedDelta;
            }
            
            mainLevel.LevelUpdate(Time.delta);
            
            
            // Renderer Tests
            renderer.Clear();
            
            mainLevel.LevelRender(renderer);

            // Renderer Tests
            
            mainWindow.swapBuffers();
        }

        return 0;
    }
}