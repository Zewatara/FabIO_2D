#include "Graphics/Animation.h"

#include <algorithm>
#include <cmath>

#include "Engine/Console.h"

namespace Engine
{
    namespace
    {
        void LogAnimationError(const std::string& message)
        {
            Console::Get().Error("[Animation] " + message);
        }
    }

    void AnimationPlayer::Play(const AnimationClip& animationClip)
    {
        clip = animationClip;
        elapsedTime = 0.0f;
        playing = true;
        finished = false;
    }

    void AnimationPlayer::Stop()
    {
        elapsedTime = 0.0f;
        playing = false;
        finished = false;
    }

    void AnimationPlayer::Pause()  { playing = false; }
    void AnimationPlayer::Resume() { if (!finished) playing = true; }

    void AnimationPlayer::SetFrame(int frame)
    {
        if (clip.framesPerSecond <= 0.0f)
            return;

        const int lastFrame{ std::max(clip.frameCount, 1) - 1 };
        const int localFrame{ std::clamp(frame - clip.startFrame, 0, lastFrame) };
        
        elapsedTime = (localFrame + 0.5f) / clip.framesPerSecond;
        finished = false;
    }

    void AnimationPlayer::Update(float deltaTime)
    {
        if (!playing || clip.framesPerSecond <= 0.0f)
            return;

        elapsedTime += deltaTime * std::max(speed, 0.0f);

        const float duration{ clip.frameCount / clip.framesPerSecond };

        if (clip.loop)
        {
            if (duration > 0.0f)
                elapsedTime = std::fmod(elapsedTime, duration);
        }
        else if (elapsedTime >= duration)
        {
            elapsedTime = duration;
            playing = false;
            finished = true;
        }
    }

    int AnimationPlayer::GetCurrentFrame() const
    {
        const int lastFrame{ std::max(clip.frameCount, 1) - 1 };
        const int localFrame{ static_cast<int>(elapsedTime * clip.framesPerSecond) };

        return clip.startFrame + std::min(localFrame, lastFrame);
    }

    void AnimatedSprite::SetSheet(const std::string& texturePath, int columns, int rows, bool useMagentaColorKey)
    {
        sprite.texturePath = texturePath;
        sprite.columnCount = columns;
        sprite.rowCount = rows;
        sprite.useMagentaColorKey = useMagentaColorKey;
    }

    void AnimatedSprite::AddClip(const std::string& name, const AnimationClip& clip)
    {
        clips[name] = clip;
    }

    bool AnimatedSprite::Play(const std::string& name, bool restart)
    {
        const auto it{ clips.find(name) };
        if (it == clips.end())
        {
            LogAnimationError("Clip '" + name + "' DoesNotExist (sheet: '" + sprite.texturePath + "')");
            return false;
        }

        if (!restart && name == currentClip && player.IsPlaying())
            return true;

        currentClip = name;
        player.Play(it->second);
        sprite.frame = player.GetCurrentFrame();
        return true;
    }

    void AnimatedSprite::Stop()
    {
        player.Stop();
        sprite.frame = player.GetCurrentFrame();
    }

    void AnimatedSprite::Pause()  { player.Pause(); }
    void AnimatedSprite::Resume() { player.Resume(); }

    void AnimatedSprite::SetFrame(int frame)
    {
        player.Pause();
        player.SetFrame(frame);
        sprite.frame = frame;
    }

    void AnimatedSprite::SetSpeed(float speed) { player.speed = speed; }

    bool AnimatedSprite::IsPlaying() const  { return player.IsPlaying(); }
    bool AnimatedSprite::IsFinished() const { return player.IsFinished(); }

    void AnimatedSprite::Update(float deltaTime)
    {
        if (!player.IsPlaying())
            return;

        player.Update(deltaTime);
        sprite.frame = player.GetCurrentFrame();
    }
}