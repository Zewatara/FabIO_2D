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
            bool required = true;
            std::function<void(Object&, const nlohmann::json&)> apply;
        };

	public:
		virtual ~Object() = default;
	
	protected:
	virtual void Update(float deltaTime) { (void)deltaTime; }
	virtual void FixedUpdate(float fixedDelta) { (void)fixedDelta; }
	
	private:
	friend class Level;
	};
        virtual ~Object() = default;
        virtual const std::vector<Field>& GetSchema() const = 0;

    protected:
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
    };
}