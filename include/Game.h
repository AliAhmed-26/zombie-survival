#include "Map.h"
#include "Player.h"
#include "Zombie.h"
#include "weakZombie.h"
#include "strongZombie.h"
#include "Weapon.h"
#include "Ammo.h"
#include "Bullet.h"
#include <memory>
#include "GameOverScreen.h"
#include "LeaderBoard.h"

class Game
{
private:
    Map map;
    Player player;

    std::vector<std::unique_ptr<Zombie>> zombies;
    Weapon weapon;
    std::vector<Bullet> bullets;

    float sendZombieTimer = 0.0f;
    float sendZombieInterval = 5.0f;
    int maxZombies = 80;
    int score = 0;
    GameOverScreen gameOverScreen;
    bool gameOver = false;
    bool scoreSaved = false;
    std::string username;
    bool waitForMouseRelease = true;
    LeaderBoard leaderboard;
    bool showLeaderboard = false;

public:
    Game(
        // player
        Vector2 position_player, float speed_player, Color color_player, float width_player, float height_player, unsigned int maxHealth_player = 100,
        // weapon
        const std::string &name_weapon = "Pistol", int damage_weapon = 25, float fireRate_weapon = 3.0f, float bulletSpeed_weapon = 600.0f, float reloadTime_weapon = 1.5f, int magazineSize_weapon = 12, int maxReserve_weapon = 60);

    Vector2 getRandomPosition();
    void handleInput();
    void update(float deltaTime);
    void updateZombies(float deltaTime);
    void updateBullets(float deltaTime);
    void checkBulletCollisions();
    void checkZombieAttacks(float deltaTime);
    void draw();
    void getRandomZombie();
    void play();
    void drawAmmo() const;
    void drawGameTitle() const;
    void drawScore() const;
    void ResetGame();
    void setUsername(const std::string &name);
};
