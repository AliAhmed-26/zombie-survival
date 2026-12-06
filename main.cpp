#include "raylib.h"
#include "Game.h"
#include "LoginScreen.h"
#include <ctime>
#include <cstdlib>

int main()
{
    srand(time(0));

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(1672, 941, "Zombie Survival");
    MaximizeWindow();
    SetTargetFPS(60);

    {
        LoginScreen loginScreen(
            "assets/environment/map.png",
            (float)GetScreenWidth(),
            (float)GetScreenHeight()
        );

        // Login screen loop
        while (!WindowShouldClose() && !loginScreen.isLoginSuccessful())
        {
            loginScreen.handleInput();

            BeginDrawing();
            ClearBackground(BLACK);
            loginScreen.draw();
            EndDrawing();
        }

        // Game sirf successful login ke baad start hoga
        if (loginScreen.isLoginSuccessful())
        {
            Game game(

                // Player
                {1500, 400},
                200.0f,
                WHITE,
                110.0f,
                110.0f,
                100,

                // Weapon
                "Pistol",
                25,
                1.0f,
                600.0f,
                1.0f,
                12,
                100
            );

            // Logged-in username Game ko pass karo
            game.setUsername(loginScreen.getLoggedInUsername());

            // Start game
            game.play();
        }
    }

    CloseWindow();

    return 0;
}