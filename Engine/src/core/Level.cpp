#include "Core/Level.h"
#include "Engine/Console.h"

namespace Engine
{
	Level::Level()
	{
		b2WorldDef worldDef = b2DefaultWorldDef();
		worldDef.gravity = { worldXGravity, worldYGravity };

		worldLevel = b2CreateWorld(&worldDef);

		Console::Get().System("Creating Box2D world...");
	}

	Level::~Level()
	{
		b2DestroyWorld(worldLevel);
	}
}