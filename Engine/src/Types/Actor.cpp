#include "Types/Actor.h"

#include "Engine/Console.h"

namespace Engine
{
	Actor::Actor()
	{
		Console::Get().Warning("Hello");
	}
}