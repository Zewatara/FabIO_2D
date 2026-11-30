#pragma once

#include <string>

namespace Engine
{
	class Level
	{
	public:
		Level();
		~Level();

        template<typename T>
        void CreateObject(const std::string& path)
        {
            Console::Get().Log(typeid(T).name());

            if constexpr (std::is_same_v<T, Actor>)
            {
                T* object = new T();
                Console::Get().Log(object);
            }
        }
	};
}