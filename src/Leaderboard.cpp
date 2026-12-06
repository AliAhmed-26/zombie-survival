#include "LeaderBoard.h"
#include <iostream>
#include <fstream>
#include <algorithm>

void LeaderBoard::loadFromFile(const std::string &filename) // filename is actually the path of file
{
    scores.clear();               // Clearing existing elements
    std::ifstream file(filename); // Input file stream

    if (!file.is_open()) // For error handling
    {
        std::cout << "Unable to open leaderboard file!\n";
        return;
    }
    std::string username;
    int points;

    while (file >> username >> points) // Read username first then points from the file
    {
        Score newScore;

        newScore.username = username;
        newScore.points = points;

        scores.push_back(newScore); // Add elements at the end of vector
    }

    file.close(); // Closing file after reading

    sortScores();
}

void LeaderBoard::saveToFile(const std::string &filename) const
{
    std::ofstream file(filename); // Output file stream

    if (!file.is_open())
    {
        std::cout << "Unable to save leaderboard!\n";
        return;
    }

    for (const Score &score : scores)
    {
        file << score.username << " "
             << score.points << "\n"; // Write in the file
    }

    file.close();
}

void LeaderBoard::addScore(std::string username, int points)
{
    Score newScore;

    newScore.username = username;
    newScore.points = points;

    scores.push_back(newScore); // pushing contents in vector

    sortScores();
}

void LeaderBoard::sortScores()
{
    std::sort(                             // Sorting in the algorithm
        scores.begin(),                    // First element in the vector
        scores.end(),                      // Last element in the vector
        [](const Score &a, const Score &b) // Lambda function which does not need any name
        {
            return a.points > b.points; // To sort in descending order
        });
}

void LeaderBoard::draw() const
{
    float screenWidth = (float)GetScreenWidth();
    float screenHeight = (float)GetScreenHeight();

    // Background overlay
    DrawRectangle(0, 0, (int)screenWidth, (int)screenHeight,
                  Fade(BLACK, 0.70f));

    // Panel
    float panelWidth = 760.0f;
    float panelHeight = 650.0f;

    float panelX = (screenWidth - panelWidth) / 2.0f;
    float panelY = (screenHeight - panelHeight) / 2.0f;

    Rectangle panel = {panelX, panelY, panelWidth, panelHeight};

    Color navy = {15, 23, 42, 255};
    Color darkBlue = {30, 41, 59, 255};
    Color buttonBlue = {0, 100, 180, 255};

    DrawRectangleRounded(panel, 0.08f, 12, Fade(navy, 0.98f));
    DrawRectangleRoundedLinesEx(panel, 0.08f, 12, 2.0f, SKYBLUE);

    // Title
    const char *title = "LEADERBOARD";

    DrawText(title,
             (int)(screenWidth - MeasureText(title, 40)) / 2,
             (int)panelY + 35,
             40, SKYBLUE);

    const char *subtitle = "TOP 10 PLAYERS";

    DrawText(subtitle,
             (int)(screenWidth - MeasureText(subtitle, 18)) / 2,
             (int)panelY + 85,
             18, LIGHTGRAY);

    // Column headings
    float headingY = panelY + 145;

    DrawText("RANK", (int)panelX + 90, (int)headingY, 20, SKYBLUE);
    DrawText("USERNAME", (int)panelX + 240, (int)headingY, 20, SKYBLUE);
    DrawText("SCORE", (int)panelX + 570, (int)headingY, 20, SKYBLUE);

    DrawLine((int)panelX + 50, (int)headingY + 35,
             (int)panelX + panelWidth - 50,
             (int)headingY + 35, SKYBLUE);

    // Leaderboard rows
    int displayCount = (scores.size() < 10) ? (int)scores.size() : 10;

    if (displayCount == 0)
    {
        const char *emptyText = "No scores available yet!";

        DrawText(emptyText,
                 (int)(screenWidth - MeasureText(emptyText, 22)) / 2,
                 (int)panelY + 290,
                 22, LIGHTGRAY);
    }

    for (int i = 0; i < displayCount; i++)
    {
        float rowY = headingY + 55 + i * 42;

        // Row background
        Rectangle row = {
            panelX + 45,
            rowY - 7,
            panelWidth - 90,
            36};

        DrawRectangleRounded(row, 0.25f, 8,
                             Fade(darkBlue, 0.65f));

        Color rowColor = (i == 0) ? SKYBLUE : WHITE;

        DrawText(TextFormat("%d", i + 1),
                 (int)panelX + 105, (int)rowY,
                 20, rowColor);

        DrawText(scores[i].username.c_str(),
                 (int)panelX + 240, (int)rowY,
                 20, WHITE);

        DrawText(TextFormat("%d", scores[i].points),
                 (int)panelX + 590, (int)rowY,
                 20, rowColor);
    }

    // Back button
    Rectangle backButton = {
        screenWidth / 2.0f - 75.0f,
        panelY + 570.0f,
        150.0f,
        50.0f};

    DrawRectangleRounded(backButton, 0.2f, 8, buttonBlue);
    DrawRectangleRoundedLinesEx(backButton, 0.2f, 8, 2.0f, WHITE);

    const char *backText = "BACK";

    DrawText(
        backText,
        (int)(backButton.x + (backButton.width - MeasureText(backText, 22)) / 2),
        (int)(backButton.y + (backButton.height - 22) / 2),
        22,
        WHITE);
}
