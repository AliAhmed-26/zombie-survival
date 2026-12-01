#include "LeaderBoard.h"
#include <iostream>
#include <fstream>
#include <algorithm>

void LeaderBoard::loadFromFile(const std::string& filename) //filename is actually the path of file 
{
    scores.clear();     //Clearing existing elements
    std::ifstream file(filename);                   //Input file stream

    if(!file.is_open())     //For error handling
    {
        std::cout << "Unable to open leaderboard file!\n";
        return;
    }
    std::string username;
    int points;

    while(file >> username >> points)           //Read username first then points from the file
    {
        Score newScore;

        newScore.username = username;
        newScore.points = points;

        scores.push_back(newScore);     //Add elements at the end of vector
    }

    file.close();           //Closing file after reading

    sortScores();
}

void LeaderBoard::saveToFile(const std::string& filename) const
{
    std::ofstream file(filename);       //Output file stream

    if(!file.is_open())
    {
        std::cout << "Unable to save leaderboard!\n";
        return;
    }

    for(const Score& score : scores)
    {
        file << score.username << " "
             << score.points << "\n";       //Write in the file
    }

    file.close();
}

void LeaderBoard::addScore(std::string username, int points)
{
    Score newScore;

    newScore.username = username;
    newScore.points = points;

    scores.push_back(newScore);         //pushing contents in vector

    sortScores();
}


void LeaderBoard::sortScores()
{
    std::sort(                          //Sorting in the algorithm
        scores.begin(),                 //First element in the vector
        scores.end(),                   //Last element in the vector
        [](const Score& a, const Score& b)      //Lambda function which does not need any name
        {
            return a.points > b.points;         //To sort in descending order
        }
    );
}

void LeaderBoard::draw() const
{
    DrawText("LEADERBOARD", 300, 80, 40, GOLD);

    DrawText("RANK", 200, 150, 25, SKYBLUE);
    DrawText("USERNAME", 320, 150, 25, SKYBLUE);
    DrawText("SCORE", 550, 150, 25, SKYBLUE);

    int displayCount = (scores.size() < 10) ? scores.size() : 10;

    for (int i = 0; i < displayCount; i++)
    {                                           //For counting 
        DrawText(
            TextFormat("%d", i + 1),
            200,
            200 + i * 40,
            22,
            WHITE
        );

        DrawText(                               //To display usernames
            scores[i].username.c_str(),
            320,
            200 + i * 40,
            22,
            WHITE
        );

        DrawText(                               //To display scores
            TextFormat("%d", scores[i].points),
            550,
            200 + i * 40,
            22,
            WHITE
        );
    }
}