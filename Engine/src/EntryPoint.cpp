#include <exception>
#include <iostream>
#include <memory>
#include "Engine.h"
#include "Game.h"

int main()
{
    try
    {
        std::unique_ptr<Engine::Game> game = create_game();

        Engine::Runtime runtime{ game->config() };
        Engine::GameContext context{ runtime };

        game->setup(context);

        // por aq tb pra criar o level o primeiro level
        return runtime.Run();
    }
    catch (const std::exception& error)
    {
        std::cerr << "Fatal error: " << error.what() << '\n';
    }
    return 1;
}