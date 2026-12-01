#pragma once

#include <string>
#include <type_traits>
#include <typeinfo>
#include <vector>
#include <memory>

#include "Types/Actor.h"
#include <box2d/box2d.h>

namespace Engine
{
    class Level
    {
    public:
        Level();
        ~Level();

        template<typename T>
        struct is_actor : std::is_base_of<Actor, T> {};

        //temporary check
        template<typename T>
        struct is_object : std::is_base_of<Object, T> {};

        // ANY supported spawnable types
        template<typename T>
        struct is_spawnable_object : std::disjunction<is_actor<T>, is_object<T>>{};

        //Creates supported objects inside the level
        template<typename T>
        void CreateObject(const std::string& path)
        {
            if constexpr (is_spawnable_object<T>::value)
            {
                auto object = std::make_unique<T>();
                levelObjects.push_back(std::move(object));

                return;
            }

            Console::Get().Warning("Attempt to create unsupported object: " + std::string(typeid(T).name()));
        }
    private:
        b2WorldId worldLevel = b2_nullWorldId;
        float worldXGravity{ 0.0f };
        float worldYGravity{ 0.0f };

        std::vector<std::unique_ptr<Object>> levelObjects;
    };
}