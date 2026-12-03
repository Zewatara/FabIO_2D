#pragma once

#include <string>
#include <type_traits>
#include <typeinfo>
#include <vector>
#include <memory>
#include <filesystem>

#include "Types/Actor.h"
#include "Types/Object.h"
#include <box2d/box2d.h>

#include <nlohmann/json.hpp>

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
                Instantiate([]() -> std::unique_ptr<Object>{ return std::make_unique<T>(); }, path);
                return;
            }

            Console::Get().Warning("Attempt to create unsupported object: " + std::string(typeid(T).name()));
        }

    private:
        friend class Runtime;
        
        void LevelUpdate(float deltaTime);
        void LevelFixedUpdate(float fixedDelta);
        void LevelRender(Renderer& renderer);
        
        b2WorldId worldLevel = b2_nullWorldId;
        float worldXGravity{ 0.0f };
        float worldYGravity{ 0.0f };

        
        void Instantiate(std::function<std::unique_ptr<Object>()> objectClass, const std::string& path);
        
        std::vector<std::unique_ptr<Object>> levelObjects;
        std::vector<Actor*> actors;
    };
}