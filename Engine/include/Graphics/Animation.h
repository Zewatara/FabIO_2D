#pragma once
#include <string>
#include <unordered_map>
#include "Graphics/Renderer.h"

namespace Engine
{
    struct AnimationClip
    {
        int startFrame{ 0 };
        int frameCount{ 1 };
        float framesPerSecond{ 24.0f };
        bool loop{ false };
    };
    
    struct AnimationPlayer
    {
        float speed{ 1.0f };

        void Play(const AnimationClip& animationClip);
        void Stop();
        void Pause();
        void Resume();
        void SetFrame(int frame);
        void Update(float deltaTime);

        int GetCurrentFrame() const;
        bool IsPlaying() const  { return playing; }
        bool IsFinished() const { return finished; }

    private:
        AnimationClip clip{};
        float elapsedTime{ 0.0f };
        bool playing{ false };
        bool finished{ false };
    };

    class AnimatedSprite
    {
    public:
        SpriteDrawData sprite{};

        void SetSheet(const std::string& texturePath, int columns, int rows, bool useMagentaColorKey = true);
        void AddClip(const std::string& name, const AnimationClip& clip);
        
        bool Play(const std::string& name, bool restart = false);
        void Stop();
        void Pause();
        void Resume();

        void SetFrame(int frame);
        void SetSpeed(float speed);

        bool IsPlaying() const;
        bool IsFinished() const;
        const std::string& GetCurrentClipName() const { return currentClip; }

        void Update(float deltaTime); // called by the loop probably level.cpp

    private:
        AnimationPlayer player{};
        std::unordered_map<std::string, AnimationClip> clips{};
        std::string currentClip{};
    };
}