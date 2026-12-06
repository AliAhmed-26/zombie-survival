#pragma once
#include "Zombie.h"
#include "raylib.h"

class StrongZombie : public Zombie
{
protected:
    

public:
    StrongZombie(Vector2 position_arg);
    void load();
    void unload();
    int getScoreValue() const override;
    void draw() const override;
};