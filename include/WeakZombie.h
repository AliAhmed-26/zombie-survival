#pragma once
#include "Zombie.h"
#include "raylib.h"

class WeakZombie : public Zombie
{
protected:
   

public:
    WeakZombie(Vector2 position_arg);
    void load();
    int getScoreValue() const override;
    void unload();
    void draw() const override;
};