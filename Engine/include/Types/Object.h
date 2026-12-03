#pragma once

#include <functional>
#include <string>
#include <vector>
#include <nlohmann/json.hpp>
#include "Graphics/Renderer.h"
namespace Engine
{
    class Object
    {
    public:
        struct Field
        {
            std::string lookupName;
            bool required = true;
            std::function<void(Object&, const nlohmann::json&)> apply;
        };
        
        virtual ~Object() = default;
        virtual const std::vector<Field>& GetSchema() const = 0;

    protected:
        virtual void OnGameStart(){}
        virtual void Update(float deltaTime) { (void)deltaTime; }
        virtual void FixedUpdate(float fixedDelta) { (void)fixedDelta; }
    
        // Owner = class that owns the member, T = its type (deduced from the pointer)
        template <class Owner, class T>
        static Field MakeField(std::string name, T Owner::* member, bool required = true)
        {
            return { std::move(name), required,
                [member](Object& object, const nlohmann::json& value)
                {
                    static_cast<Owner&>(object).*member = value.get<T>();
                } };
        }
        
        virtual void EngineCreated() { OnGameStart(); }
        virtual void EngineUpdate(float deltaTime) { Update(deltaTime); }
        virtual void EngineRender(Renderer& renderer) { (void)renderer; }
        
        private:
        friend class Level;
    };
}