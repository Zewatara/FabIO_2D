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
                MakeField("texturePath", &Actor::texturePath, true),
                MakeField("spriteTotal", &Actor::spriteTotal, true),
                MakeField("spriteXNum",  &Actor::spriteXNum, true),
                MakeField("spriteYNum",  &Actor::spriteYNum, true),
            };
            return schema;
        }

        std::string texturePath{};
        int spriteTotal{};
        int spriteXNum{};
        int spriteYNum{};
    };
}