#pragma once

#include "Types/Object.h"

namespace Engine
{
    class Actor : public Object
    {
    public:
        const std::vector<Field>& GetSchema() const override
        {
            static const std::vector<Field> schema =
            {
                MakeField("texturePath", &Actor::texturePath),
                MakeField("spriteTotal", &Actor::spriteTotal),
                MakeField("spriteXNum",  &Actor::spriteXNum),
                MakeField("spriteYNum",  &Actor::spriteYNum),
            };
            return schema;
        }

        std::string texturePath{};
        int spriteTotal{};
        int spriteXNum{};
        int spriteYNum{};
    };
}