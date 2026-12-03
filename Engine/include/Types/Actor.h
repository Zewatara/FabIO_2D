#pragma once

#include "Types/Object.h"
#include "Graphics/Animation.h"

namespace Engine
{
    class Actor : public Object
    {
    public:
        const std::vector<Field>& GetSchema() const override
        {
            static const std::vector<Field> schema =
            {
                MakeField("texturePath", &Actor::texturePath, true),
                MakeField("spriteTotal", &Actor::spriteTotal, false),
                MakeField("spriteXNum",  &Actor::spriteXNum, false),
                MakeField("spriteYNum",  &Actor::spriteYNum, false),
                MakeField("x",        &Actor::x, false),
                MakeField("y",        &Actor::y, false),
                MakeField("width",    &Actor::width, true),
                MakeField("height",   &Actor::height, true),
                MakeField("rotation", &Actor::rotationDegrees, false),
            };
            return schema;
        }

        std::string texturePath{"assets/Ship1.bmp"};
        int spriteTotal{1};
        int spriteXNum{1};
        int spriteYNum{1};
        
        float x{ 0.0f };
        float y{ 0.0f };
        float width{ 64.0f };
        float height{ 64.0f };
        float rotationDegrees{ 0.0f };
        
        void AddAnimation(const std::string& name, const AnimationClip& clip);
        bool PlayAnimation(const std::string& name, bool restart = false);
        void StopAnimation();
        void PauseAnimation();
        void ResumeAnimation();
        void SetAnimationFrame(int frame);
        void SetAnimationSpeed(float speed);
        bool IsAnimationPlaying() const;
        bool IsAnimationFinished() const;
    private:
        void EngineCreated() override;
        void EngineUpdate(float deltaTime) override;
        void EngineRender(Renderer& renderer) override;


        const SpriteDrawData& BuildSprite();
        AnimatedSprite animatedSprite{};
    };
}