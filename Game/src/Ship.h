#pragma once

#include "Types/Actor.h"

class Ship : public Engine::Actor
{
protected:
    void OnGameStart() override;
    void Update(float deltaTime) override;

private:
    float speed{ 300.0f };
};