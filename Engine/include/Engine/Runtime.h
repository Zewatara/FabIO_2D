#pragma once
#include <Graphics/Window.h>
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

        Window& window() { return mainWindow; }
        const DeltaTime& time() const { return Time; }

    private:
        Window mainWindow;
        bool quitRequested = false;
        DeltaTime Time;
    };
}