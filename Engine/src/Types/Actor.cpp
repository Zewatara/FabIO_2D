#include "Types/Actor.h"
#include <algorithm>

namespace Engine
{
    void Actor::AddAnimation(const std::string& name, const AnimationClip& clip) { animatedSprite.AddClip(name, clip); }
    bool Actor::PlayAnimation(const std::string& name, bool restart) { return animatedSprite.Play(name, restart); }
    void Actor::StopAnimation() { animatedSprite.Stop(); }
    void Actor::PauseAnimation() { animatedSprite.Pause(); }
    void Actor::ResumeAnimation() { animatedSprite.Resume(); }
    void Actor::SetAnimationFrame(int frame) { animatedSprite.SetFrame(frame); }
    void Actor::SetAnimationSpeed(float speed) { animatedSprite.SetSpeed(speed); }
    bool Actor::IsAnimationPlaying() const { return animatedSprite.IsPlaying(); }
    bool Actor::IsAnimationFinished() const  { return animatedSprite.IsFinished(); }

    void Actor::EngineCreated()
    {
        animatedSprite.SetSheet(texturePath, std::max(spriteXNum, 1), std::max(spriteYNum, 1));
        Object::EngineCreated();
    }
    
    void Actor::EngineUpdate(float deltaTime)
    {
        animatedSprite.Update(deltaTime);
        
        Object::EngineUpdate(deltaTime); // to run Update() on the objects
    }
    
    void Actor::EngineRender(Renderer& renderer)
    {
        renderer.Render(BuildSprite());
    }
    
    const SpriteDrawData& Actor::BuildSprite()
    {
        animatedSprite.sprite.position = glm::vec2{ x, y };
        animatedSprite.sprite.size = glm::vec2{ width, height };
        animatedSprite.sprite.rotationDegrees = rotationDegrees;
        return animatedSprite.sprite;
    }
    
}