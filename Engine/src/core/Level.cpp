#include "Core/Level.h"

#include "Types/Actor.h"
#include "Engine/Console.h"

#include <string>
#include <type_traits>
#include <typeinfo>

namespace Engine
{

    Level::Level()
    {
        Console::Get().Warning("level on");
        CreateObject<Actor>("Hello");
    }
	Level::~Level(){}
}