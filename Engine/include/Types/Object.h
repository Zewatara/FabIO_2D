#pragma once

#include <functional>
#include <string>
#include <vector>
#include <nlohmann/json.hpp>

namespace Engine
{
    class Object
    {
    public:
        struct Field
        {
            std::string lookupName;
            std::function<void(Object&, const nlohmann::json&)> apply;
            bool required = true;
        };

        virtual ~Object() = default;
        virtual const std::vector<Field>& GetSchema() const = 0;

    protected:
        template <class Owner, class T>
        static Field MakeField(std::string name, T Owner::* member, bool required = true)
        {
            return { std::move(name), [member](Object& object, const nlohmann::json& value) { static_cast<Owner&>(object).*member = value.get<T>(); }, required };
        }
    };
}