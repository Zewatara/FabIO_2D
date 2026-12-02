#pragma once
#include <Graphics/Window.h>
#include <Engine/Console.h>
#include <Core/Level.h>
#include <cstdint>

namespace Engine
{
    struct EngineConfig;

    struct DeltaTime
    {
        float delta = 0.0f;
        float fixedDelta = 0.02f;
        double elapsed = 0.0;        // total time passed
        std::uint64_t frame = 0;     // current frame number
    };
    
    class Runtime final
    {
    public:
        explicit Runtime(const EngineConfig& params);
        ~Runtime() = default;

        Runtime(const Runtime&) = delete;
        Runtime& operator=(const Runtime&) = delete;

        int Run();

        void quit() { quitRequested = true; }

        Console& console() { return mainConsole; }
        Window& window() { return mainWindow; }
        Level& level() { return mainLevel; }
        const DeltaTime& time() const { return Time; }
        
    protected:
        //virtual void OnInit() {}
        //virtual void OnUpdate(float dt) {}   // dt in seconds
        //virtual void OnRender() {}
        //virtual void OnShutdown() {}
        
        
    private:
        bool Init();
        void Shutdown();
        
        Console mainConsole;
        Window mainWindow;
        Level mainLevel;
        bool quitRequested = false;
        DeltaTime Time;
    };
}