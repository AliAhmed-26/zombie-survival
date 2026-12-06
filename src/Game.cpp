#include <iostream>
#include "Game.h"

using namespace std;

Game::Game(
    // Player
    Vector2 position_player,
    float speed_player,
    Color color_player,
    float width_player,
    float height_player,
    unsigned int maxHealth_player,

    // Weapon
    const std::string &name_weapon,
    int damage_weapon,
    float fireRate_weapon,
    float bulletSpeed_weapon,
    float reloadTime_weapon,
    int magazineSize_weapon,
    int maxReserve_weapon)
    : player{
          position_player,
          speed_player,
          color_player,
          width_player,
          height_player,
          maxHealth_player},
      weapon{
          name_weapon,
          damage_weapon,
          fireRate_weapon,
          bulletSpeed_weapon,
          reloadTime_weapon,
          magazineSize_weapon,
          maxReserve_weapon}
{
}

void Game::setUsername(const std::string &name)
{
    username = name;
}

void Game::ResetGame()
{
    player.reset();
    zombies.clear();
    bullets.clear();

    score = 0;
    gameOver = false;
    scoreSaved = false;
    showLeaderboard = false;

    weapon.Reset();
}

// GAME TITLE
void Game::drawGameTitle() const
{
    const char *title = "ZOMBIE SURVIVAL";

    const float panelWidth = 260.0f;
    const float panelHeight = 75.0f;

    const float panelX = (GetScreenWidth() - panelWidth) / 2.0f;
    const float panelY = 20.0f;

    Rectangle panel = {panelX, panelY, panelWidth, panelHeight};

    DrawRectangleRounded(panel, 0.12f, 8, Fade(DARKGRAY, 0.9f));
    DrawRectangleRoundedLinesEx(panel, 0.12f, 8, 2.0f, WHITE);

    DrawText(
        title,
        panelX + (panelWidth - MeasureText(title, 25)) / 2.0f,
        panelY + 24.0f,
        25,
        RED);
}

// RANDOM ZOMBIE POSITION
Vector2 Game::getRandomPosition()
{
    Vector2 randomPosition;

    int side = rand() % 4;

    switch (side)
    {
    case 0: // Left
        randomPosition = {
            -30.0f,
            (float)(rand() % GetScreenHeight())};
        break;

    case 1: // Right
        randomPosition = {
            (float)GetScreenWidth() + 30.0f,
            (float)(rand() % GetScreenHeight())};
        break;

    case 2: // Top
        randomPosition = {
            (float)(rand() % GetScreenWidth()),
            -30.0f};
        break;

    case 3: // Bottom
        randomPosition = {
            (float)(rand() % GetScreenWidth()),
            (float)GetScreenHeight() + 30.0f};
        break;
    }

    return randomPosition;
}

// SPAWN ZOMBIE
void Game::getRandomZombie()
{
    int randomZombie = rand() % 2;

    if (randomZombie == 0)
    {
        zombies.push_back(
            std::make_unique<WeakZombie>(getRandomPosition()));
    }
    else
    {
        zombies.push_back(
            std::make_unique<StrongZombie>(getRandomPosition()));
    }
}

// HANDLE INPUT
void Game::handleInput()
{
    if (waitForMouseRelease)
    {
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
            return;

        waitForMouseRelease = false;
    }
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
}

// UPDATE GAME
void Game::update(float deltaTime)
{
    player.move(deltaTime, map.getObstacles());
    player.rotateTowardsMouse();

    weapon.Update(deltaTime);

    // Zombie spawning
    sendZombieTimer += deltaTime;

    if (sendZombieTimer >= sendZombieInterval)
    {
        if (zombies.size() < maxZombies)
        {
            getRandomZombie();
        }

        sendZombieTimer = 0;
    }

    updateZombies(deltaTime);
    updateBullets(deltaTime);
    checkBulletCollisions();
    checkZombieAttacks(deltaTime);
}

// UPDATE ZOMBIES
void Game::updateZombies(float deltaTime)
{
    for (auto &zombie : zombies)
    {
        zombie->followPlayer(
            player.getPosition(),
            deltaTime);

        zombie->move(
            deltaTime,
            map.getObstacles());
    }
}

// UPDATE BULLETS
void Game::updateBullets(float deltaTime)
{
    for (auto &bullet : bullets)
    {
        bullet.Update(deltaTime);
    }
}

void Game::drawScore() const
{
    const char *scoreText = TextFormat("SCORE: %d", score);

    DrawText(
        scoreText,
        GetScreenWidth() / 2 - MeasureText(scoreText, 20) / 2,
        110,
        20,
        WHITE);
}

// BULLET-ZOMBIE COLLISION
void Game::checkBulletCollisions()
{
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
                (*zombie)->takeDamage(bullet.GetDamage());

                if ((*zombie)->getHealth() <= 0)
                {
                    score += (*zombie)->getScoreValue();
                    zombies.erase(zombie);
                }

                bullet.Deactivate();
                break;
            }
            else
            {
                zombie++;
            }
        }
    }
}

// ZOMBIE-PLAYER ATTACK
void Game::checkZombieAttacks(float deltaTime)
{
    for (auto &zombie : zombies)
    {
        zombie->updateCooldown(deltaTime);

        if (zombie->canAttack() &&
            CheckCollisionRecs(
                zombie->getBounds(),
                player.getPlayer()))
        {
            player.takeDamage(zombie->getDamage());
            zombie->startAttackCooldown();
        }
    }

    // Check player death after all zombie attacks
    if (player.getHealth() <= 0 && !gameOver)
    {
        gameOver = true;

        gameOverScreen.SetFinalScore(score);
        gameOverScreen.SaveHighScore(username);
        leaderboard.loadFromFile("highscores.txt");
        scoreSaved = true;
    }
}
// AMMO
void Game::drawAmmo() const

{
    const float panelWidth = 260.0f;
    const float panelHeight = 75.0f;
    const float panelY = 20.0f;

    const float panelX = GetScreenWidth() - panelWidth - 20.0f;

    const Ammo &ammo = weapon.GetAmmo();

    int current = ammo.GetCurrentMagazine();
    int magazine = ammo.GetMagazineSize();
    int reserve = ammo.GetReserveAmmo();

    Rectangle panel = {
        panelX, panelY,
        panelWidth, panelHeight};

    // Background
    DrawRectangleRounded(panel, 0.15f, 8, Fade(DARKGRAY, 0.9f));
    DrawRectangleRoundedLinesEx(panel, 0.15f, 8, 2.0f, WHITE);

    // Ammo label
    DrawText("AMMO", panelX + 15, panelY + 10, 16, LIGHTGRAY);

    // Magazine ammo
    const char *ammoText = TextFormat("%02d / %02d", current, magazine);

    Color ammoColor = current <= 3 ? RED : WHITE;

    DrawText(
        ammoText,
        panelX + 15,
        panelY + 32,
        25,
        ammoColor);

    // Reserve ammo
    const char *reserveText = TextFormat("Reserve: %d", reserve);

    DrawText(
        reserveText,
        panelX + 112,
        panelY + 39,
        14,
        LIGHTGRAY);

    // Reloading UI
    if (weapon.IsReloading())
    {
        DrawText(
            "RELOADING...",
            panelX + 15,
            panelY + 65,
            14,
            ORANGE);

        // Progress bar
        Rectangle progressBackground = {
            panelX + 112,
            panelY + 67,
            82,
            10};

        DrawRectangleRec(progressBackground, GRAY);

        float progress = weapon.GetReloadProgress();

        if (progress < 0.0f)
            progress = 0.0f;
        if (progress > 1.0f)
            progress = 1.0f;

        DrawRectangleRec(
            {progressBackground.x,
             progressBackground.y,
             progressBackground.width * progress,
             progressBackground.height},
            ORANGE);
    }
}

// DRAW GAME
void Game::draw()
{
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
    drawGameTitle();
    drawScore();
    drawAmmo();
}

// MAIN GAME LOOP
void Game::play()
{
    while (!WindowShouldClose())
    {
        float deltaTime = GetFrameTime();

        if (!gameOver)
        {
            handleInput();
            update(deltaTime);
        }

        BeginDrawing();
        ClearBackground(BLACK);

        if (gameOver && showLeaderboard)
        {
            draw();
            leaderboard.draw();
        }
        else
        {
            draw();

            if (gameOver)
            {
                gameOverScreen.Draw();
            }
        }

        EndDrawing();

        // PLAY AGAIN
        if (gameOver && !showLeaderboard &&
            gameOverScreen.IsPlayAgainClicked())
        {
            gameOverScreen.ResetButtons();

            showLeaderboard = false;
            ResetGame();

            waitForMouseRelease = true;
        }

        // OPEN LEADERBOARD
        if (gameOver && !showLeaderboard &&
            gameOverScreen.IsLeaderboardClicked())
        {
            gameOverScreen.ResetButtons();

            leaderboard.loadFromFile("highscores.txt");
            showLeaderboard = true;
        }

        // BACK BUTTON
        // BACK BUTTON
        if (gameOver && showLeaderboard &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            Vector2 mouse = GetMousePosition();

            float panelHeight = 650.0f;
            float panelY = (GetScreenHeight() - panelHeight) / 2.0f;

            Rectangle backButton = {
                GetScreenWidth() / 2.0f - 75.0f,
                panelY + 570.0f,
                150.0f,
                50.0f};

            if (CheckCollisionPointRec(mouse, backButton))
            {
                showLeaderboard = false;
            }
        }
    }
}