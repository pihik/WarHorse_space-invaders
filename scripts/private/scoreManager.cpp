#include "../public/scoreManager.h"
#include "../../lib/leetlib.h"
#include "../public/textSpritesHandler.h"
#include <stdio.h>
#include <string>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <iomanip>
#include <random>

struct HighScoreEntry
{
    std::string name;
    int score;
    bool isPlayer = false;
};

// Number of top scores to track and display
const int NUM_HIGHSCORES = 6;

bool bHighScoreTableGenerated = false;
bool bHighScoreHasChanged = false;

int highScore = 0;
int score = 0;

HighScoreEntry highScoreTable[NUM_HIGHSCORES + 1];

void DrawScore()
{
    for (int i = 0; i < 5; ++i)
    {
        char digit = '0' + (score / static_cast<int>(pow(10, 4 - i))) % 10; // Extract digit from left to right and convert it to a character (ASCII)
        void* sprite = GetNumberSprite(digit);
        if (sprite)
        {
            int x = 680 + i * 25; // increasing x pos to prevent overlapping (last num = spacing)
            int y = 30;
            DrawSprite(sprite, x, y, 20, 15);
        }
    }
}

void IncreaseScore(int points)
{
    score += points;
}

// cache highscore to variable from file for later comparison
void LoadHighScore()
{
    FILE* f = fopen("cache/highscore.txt", "r"); // read
    if (f)
    {
        if (fscanf(f, "%d", &highScore) != 1)
        {
            highScore = 0; // fallback if read failed
        }

        fclose(f);
    }
}

// current score save on death or game over but only if it's higher than the saved high score
void SaveHighScoreIfHigher()
{
    if (score > highScore)
    {
        FILE* f = fopen("cache/highscore.txt", "w"); // write
        if (f)
        {
            fprintf(f, "%d", score);
            fclose(f);
        }

        highScore = score;
        bHighScoreHasChanged = true;
    }
}

void GenerateHighScoreTable()
{
    const char* allNames[] = {
        "ADKO", "JOZKO", "ADAM", "FRANTA", "MAJKL",
        "JIM", "SAMKO", "KATKA", "DENIS", "LUKAS"
    };

    const int nameCount = sizeof(allNames) / sizeof(allNames[0]);
    if (NUM_HIGHSCORES > nameCount)
    {
        printf("Error: not enough unique names.\n");
        return;
    }

    // Shuffle names
    std::vector<std::string> namePool(allNames, allNames + nameCount);
    std::shuffle(namePool.begin(), namePool.end(), std::default_random_engine(static_cast<unsigned>(std::time(nullptr))));

    // Fill table with random entries
    for (int i = 0; i < NUM_HIGHSCORES - 1; ++i) {
        highScoreTable[i].name = namePool[i];
        highScoreTable[i].score = std::rand() % 500;
        highScoreTable[i].isPlayer = false;
    }

	// Insert me to last pos
    highScoreTable[NUM_HIGHSCORES - 1].name = "ME";
    highScoreTable[NUM_HIGHSCORES - 1].score = highScore;
    highScoreTable[NUM_HIGHSCORES - 1].isPlayer = true;

    // Sort all scores by desc order
    std::sort(highScoreTable, highScoreTable + NUM_HIGHSCORES,
        [](const HighScoreEntry& a, const HighScoreEntry& b) { return a.score > b.score; });

    bHighScoreTableGenerated = true;
}

void DrawHighScoreTable()
{
	// Generate only if was not generated yet or if the high score has changed
    if (!bHighScoreTableGenerated || bHighScoreHasChanged)
    {
        GenerateHighScoreTable();
        bHighScoreHasChanged = false;
    }

    DrawTextOnScreen("High Scores", 280, 120, 30, 1.0f);

    int y = 200;
    const int nameX = 240;
    const int scoreX = 500;

    for (int i = 0; i < NUM_HIGHSCORES; ++i)
    {
        // Draw name
        DrawTextOnScreen(highScoreTable[i].name.c_str(), nameX, y, 30, 0.6f);

        // Draw score
        std::string scoreStr = std::to_string(highScoreTable[i].score);
        DrawTextOnScreen(scoreStr.c_str(), scoreX, y, 30, 0.6f);

        y += 30;
    }
}

void ResetScore()
{
    score = 0;
}

int GetScore()
{
    return score;
}