#include "../lib/leetlib.h"
#include "public/timeHandler.h"
#include "public/player.h"
#include "public/enemy.h"
#include "public/bullet.h"
#include "public/settings.h"
#include "public/scoreManager.h"
#include "public/textSpritesHandler.h"
#include "public/sequencer.h"
#include "public/gameEvents.h"
#include <math.h>
#include <string>

bool bShowingHighScoreTable = false;
bool prevTPressed = false;

void DrawUI() {

    DrawTextOnScreen("space invaders", 240, 30, 25, 1.0f);
    DrawHealth();
    DrawScore();
}

void RestartGame()
{
    SetHealth(3);
    ResetScore();
    ResetPlayer();
    ResetEnemies();
    ResetBullets();
    ResetTimeCounter();
    ResetSequencer();
    ResetGameState();
    ResetTextSprites();

    bShowingHighScoreTable = false;

    PlayMusic("sfx/steady_bass_loop.wav", GetMasterVolume());
}

void GameOver(bool bWon)
{
    SaveHighScoreIfHigher();

    bool tPressed = IsKeyDown('T');
    if (IsKeyDown('R'))
    {
        RestartGame();
        return;
    }
    else if (tPressed && !prevTPressed) // to prevent toggling on every frame
    {
        bShowingHighScoreTable = !bShowingHighScoreTable;
    }

    prevTPressed = tPressed; // cache last state of T key

    if (bShowingHighScoreTable)
    {
        DrawHighScoreTable();
        Flip();

        return;
    }

#pragma region Print Messages

    std::string title = (bWon) ? "You won!" : "Game Over!";
    DrawTextOnScreen(title.c_str(), 300, 100, 30);

    std::string scoreStr = "Your score: " + std::to_string(GetScore());
    DrawTextOnScreen(scoreStr.c_str(), 250, 300, 25, 0.6f);

    DrawTextOnScreen("Press R to Restart", 50, 500, 25, 0.6f);
    DrawTextOnScreen("Press T to View High Scores", 50, 550, 25, 0.6f);

#pragma endregion

    Flip();
}

void GameWon()
{
    SaveHighScoreIfHigher();
}

void Game()
{
    LoadHighScore();
    InitTextSprites();

    InitPlayer();
    InitEnemies();
    InitBullets();
	InitSequencer();

    PlayMusic("sfx/steady_bass_loop.wav", GetMasterVolume());

    // Game loop
    while (!WantQuit() && !IsKeyDown(VK_ESCAPE))
    {
        if (IsGameOver())
        {
            GameOver(IsGameWon());
            continue;
        }

        IncrementTimeCounter();

        UpdatePlayer();
        UpdateAndDrawEnemies();
        UpdateBullets();
        UpdateAndDrawSequencer();
        UpdateGameState();
        CheckBulletCollisions();
        DrawPlayer();
        UpdateTimedText();
        DrawUI();

        Flip();
    }

    SaveHighScoreIfHigher();
}