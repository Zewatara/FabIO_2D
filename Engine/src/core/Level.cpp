#include "Core/Level.h"
#include "Engine/Console.h"

#include "Types/Object.h"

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

	void Level::Instantiate(std::function<std::unique_ptr<Object>()> objectClass, const std::string& path)
	{
		auto object = objectClass();
		levelObjects.push_back(std::move(object));

		Console::Get().Log(levelObjects.size());
	}
}