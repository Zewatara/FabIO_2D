#pragma once
#include <memory>
#include <Engine.h>
#include "Engine/Console.h"

namespace Engine
{
		// aqui adicionar coisas com audio etc basicamente as settings, mudei pra ficar assim pra resolver um problema q tinha antes
	class GameContext
	{
	public:
		explicit GameContext(Runtime& rt) : runtime{ rt } {}

		void quit()                        { runtime.quit(); }
		const DeltaTime& time() const      { return runtime.time(); }
		void setWindowTitle(const char* t) { runtime.window().setTitle(t); }
		int windowWidth() const            { return runtime.window().width(); }
		int windowHeight() const           { return runtime.window().height(); }
		
		Console& console() { return runtime.console(); }
		Level&   level()   { return runtime.level(); }
		
	private:
		Runtime& runtime;
	};

	class Game
	{
	public:
		virtual ~Game() = default;
		
		//called before the window exists
		virtual EngineConfig config() const { return {}; }

		// Called after the engine is ready
		virtual void setup(GameContext&) {}

		// virtual std::unique_ptr<Level> create_first_level() = 0; (smth like this) // when Level exists
	};
}

std::unique_ptr<Engine::Game> create_game();