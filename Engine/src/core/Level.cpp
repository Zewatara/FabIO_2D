
#include "Core/Level.h"
#include "Engine/Console.h"

#include "Types/Object.h"
#include "Types/Actor.h"

#include <fstream>
#include <typeinfo>

namespace Engine
{
    std::optional<nlohmann::json> Level::LoadJson(const std::filesystem::path& path)
    {
        std::ifstream file(path);
        if (!file.is_open())
        {
            Console::Get().Error("Failed to open JSON at: " + path.string());
            return std::nullopt;
        }

        try
        {
            return nlohmann::json::parse(file);
        }
        catch (const nlohmann::json::parse_error& e)
        {
            Console::Get().Warning("JSON failed to parse: " + std::string(e.what()));
            return std::nullopt;
        }
    }

    bool Level::Populate(Object& object, const nlohmann::json& data)
    {
        for (const auto& field : object.GetSchema())
        {
            auto it = data.find(field.lookupName);

            if (it == data.end())
            {
                if (!field.required)
                    continue;

                Console::Get().Error("Missing required field: " + field.lookupName);
                return false;
            }

            try
            {
                field.apply(object, *it);
            }
            catch (const nlohmann::json::exception& e)
            {
                Console::Get().Error("Bad value for '" + field.lookupName + "': " + e.what());
                return false;
            }
        }

        return true;
    }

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
        const auto data = LoadJson(std::filesystem::current_path() / path);
        if (!data) { return; }

        auto object = objectClass();
        if (!object)
        {
            Console::Get().Warning("Failed to instantiate object for: " + path);
            return;
        }

        if (!Populate(*object, *data)) { return; }


        Console::Get().System("Object created of type: " + std::string(typeid(*object).name()));
        levelObjects.push_back(std::move(object));
    }
}