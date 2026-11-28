#include <iostream>
#include "Game.h"
using namespace std;

Game::Game( // player
    Vector2 position_player, float speed_player, Color color_player, float width_player, float height_player, unsigned int maxHealth_player,
    // weapon
    const std::string &name_weapon, int damage_weapon, float fireRate_weapon, float bulletSpeed_weapon, float reloadTime_weapon, int magazineSize_weapon, int maxReserve_weapon) : player{position_player, speed_player, color_player, width_player, height_player, maxHealth_player}, weapon{name_weapon, damage_weapon, fireRate_weapon, bulletSpeed_weapon, reloadTime_weapon, magazineSize_weapon, maxReserve_weapon}
{
}

Vector2 Game::getRandomPosition()
{
    Vector2 randomPostion;
    bool isInside = false;

    do
    {
        randomPostion = {
            -30.0f,
            (float)(rand() % 900)};
        isInside = false;

        for (const auto &obstacle : map.getObstacles())
        {
            if (CheckCollisionPointRec(randomPostion, obstacle))
            {
                isInside = true;
                break;
            }
        }

    } while (isInside);

    return randomPostion;
}

void Game::getRandomZombie()
{
    float randomZombie = rand() % 2;
    if (randomZombie == 0)
    {
        zombies.push_back(std::make_unique<WeakZombie>(getRandomPosition()));
    }
    else
    {
        zombies.push_back(std::make_unique<StrongZombie>(getRandomPosition()));
    }
}

void Game::play()
{
    while (!WindowShouldClose())
    {
        float timeFrame = GetFrameTime();

        // INPUT
        player.handleInput();

        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            weapon.Fire(
                player.getCenter(),
                GetMousePosition(),
                bullets);
        }

        if (IsKeyPressed(KEY_R))
        {
            weapon.StartReload();
        }
        weapon.Update(timeFrame);

        // UPDATE
        player.move(timeFrame, map.getObstacles());
        player.rotateTowardsMouse();

        sendZombieTimer += timeFrame;
        if (sendZombieTimer >= sendZombieInterval)
        {
            if (zombies.size() <= maxZombies)
            {
                getRandomZombie();
            }
            sendZombieTimer = 0;
        }

        for (auto &zombie : zombies)
        {
            zombie->followPlayer(player.getPosition(), timeFrame);
            zombie->move(timeFrame, map.getObstacles());
        }
        for (auto &bullet : bullets)
        {
            bullet.Update(timeFrame);
        }

        for (auto &bullet : bullets)
        {
            if (!bullet.IsActive())
            {
                continue;
            }

            for (auto zombie = zombies.begin(); zombie != zombies.end();)
            {
                if (CheckCollisionCircleRec(bullet.GetPosition(), bullet.GetRadius(), (*zombie)->getBounds()))
                {
                    zombie = zombies.erase(zombie);
                    bullet.Deactivate();
                    break;
                }
                else
                {
                    zombie++;
                }
            }
        }

        for (auto &zombie : zombies)
        {
            zombie->updateCooldown(timeFrame);

            if (zombie->canAttack() &&
                CheckCollisionRecs(zombie->getBounds(), player.getPlayer()))
            {
                player.takeDamage(zombie->getDamage());
                zombie->startAttackCooldown();
            }
        }
        // DRAW
        BeginDrawing();

        ClearBackground(BLACK);

        map.draw();
        player.draw();

        for (auto &zombie : zombies)
        {
            zombie->draw();
        }

        for (auto &bullet : bullets)
        {
            bullet.Draw();
        }

        player.drawHealthBar();
        EndDrawing();
    }
}