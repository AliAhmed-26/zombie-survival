#include "GameOverScreen.h"

#include <fstream>
#include <vector>
#include <utility>
#include <string>

// One line per player: "<username> <score>"
static const char* HIGHSCORE_FILE = "highscores.txt";

GameOverScreen::GameOverScreen()
    : finalScore(0),
      playAgainClicked(false),
      leaderboardClicked(false),
      playAgainButton({0, 0, 220, 55}),
      leaderboardButton({0, 0, 220, 55})
{
}

void GameOverScreen::SetFinalScore(int score)
{
    finalScore = score;
}

void GameOverScreen::SaveHighScore(const std::string& username)
{
    if (username.empty())
        return;

    std::vector<std::pair<std::string, int>> entries;

    // Read existing scores
    std::ifstream in(HIGHSCORE_FILE);
    std::string line;

    while (std::getline(in, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        size_t pos = line.rfind(' ');

        if (pos == std::string::npos)
            continue;

        try
        {
            std::string name = line.substr(0, pos);
            int score = std::stoi(line.substr(pos + 1));

            entries.push_back({name, score});
        }
        catch (...)
        {
            // Ignore invalid lines
        }
    }

    in.close();

    // Find the player's existing score
    bool found = false;
    bool changed = false;

    for (auto& entry : entries)
    {
        if (entry.first == username)
        {
            found = true;

            if (finalScore > entry.second)
            {
                entry.second = finalScore;
                changed = true;
            }

            break;
        }
    }

    // Add a new player if not found
    if (!found)
    {
        entries.push_back({username, finalScore});
        changed = true;
    }

    // No need to rewrite the file if score did not change
    if (!changed)
        return;

    std::ofstream out(HIGHSCORE_FILE, std::ios::trunc);

    if (!out.is_open())
        return;

    for (const auto& entry : entries)
    {
        out << entry.first << " " << entry.second << '\n';
    }

    out.close();
}

void GameOverScreen::Draw()
{
    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();

    // Position buttons
    playAgainButton.x =
        screenWidth / 2.0f - playAgainButton.width / 2.0f;

    playAgainButton.y =
        screenHeight / 2.0f + 20.0f;

    leaderboardButton.x =
        screenWidth / 2.0f - leaderboardButton.width / 2.0f;

    leaderboardButton.y =
        playAgainButton.y + playAgainButton.height + 20.0f;

    // Dark overlay
    DrawRectangle(
        0, 0,
        screenWidth, screenHeight,
        Fade(BLACK, 0.75f)
    );

    // Title
    const char* title = "GAME OVER";
    int titleSize = 60;

    DrawText(
        title,
        screenWidth / 2 - MeasureText(title, titleSize) / 2,
        screenHeight / 2 - 160,
        titleSize,
        RED
    );

    // Final score
    const char* scoreText = TextFormat("Final Score: %d", finalScore);
    int scoreSize = 30;

    DrawText(
        scoreText,
        screenWidth / 2 - MeasureText(scoreText, scoreSize) / 2,
        screenHeight / 2 - 70,
        scoreSize,
        WHITE
    );

    // Mouse input
    Vector2 mouse = GetMousePosition();
    bool click = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

    bool overPlay =
        CheckCollisionPointRec(mouse, playAgainButton);

    bool overLeaderboard =
        CheckCollisionPointRec(mouse, leaderboardButton);

    // Play Again button
    DrawRectangleRec(
        playAgainButton,
        overPlay ? GREEN : DARKGREEN
    );

    DrawRectangleLinesEx(playAgainButton, 2.0f, WHITE);

    const char* playText = "Play Again";

    DrawText(
        playText,
        (int)(
            playAgainButton.x +
            playAgainButton.width / 2.0f -
            MeasureText(playText, 24) / 2.0f
        ),
        (int)(
            playAgainButton.y +
            playAgainButton.height / 2.0f - 12.0f
        ),
        24,
        WHITE
    );

    // Leaderboard button
    DrawRectangleRec(
        leaderboardButton,
        overLeaderboard ? SKYBLUE : DARKBLUE
    );

    DrawRectangleLinesEx(leaderboardButton, 2.0f, WHITE);

    const char* leaderboardText = "Leaderboard";

    DrawText(
        leaderboardText,
        (int)(
            leaderboardButton.x +
            leaderboardButton.width / 2.0f -
            MeasureText(leaderboardText, 24) / 2.0f
        ),
        (int)(
            leaderboardButton.y +
            leaderboardButton.height / 2.0f - 12.0f
        ),
        24,
        WHITE
    );

    // Set button flags for Game to read
    if (click && overPlay)
        playAgainClicked = true;

    if (click && overLeaderboard)
        leaderboardClicked = true;
}

bool GameOverScreen::IsPlayAgainClicked() const
{
    return playAgainClicked;
}

bool GameOverScreen::IsLeaderboardClicked() const
{
    return leaderboardClicked;
}

void GameOverScreen::ResetButtons()
{
    playAgainClicked = false;
    leaderboardClicked = false;
}