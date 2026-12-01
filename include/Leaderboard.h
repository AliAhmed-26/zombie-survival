#pragma once
#include "raylib.h"
#include <string>
#include <vector>

struct Score
{
    std::string username;
    int points;
};
class LeaderBoard
{
private:
    std::vector<Score> scores;

public:
    void loadFromFile(const std::string& filename);             //Read scores from file

    void saveToFile(const std::string& filename) const;         //Save scores to file

    void addScore(std::string username, int points);          //Add new score

    void sortScores();      //Sort scores in descending order

    void draw() const;      //Display leaderboard
};