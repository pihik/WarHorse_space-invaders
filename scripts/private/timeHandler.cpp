
#include "../public/timeHandler.h"
#include "../public/player.h"
#include "../../lib/leetlib.h"
#include "../public/settings.h"

const int gameOverFrameAmount = 150; // Total frames for game over sequence
const int slowDownRate = 3; // How many frames to skip before slowing down

int slowDownCounter = 0;
int gameOverFrameIndex = gameOverFrameAmount;

int timeCounter = 0;

bool bIsGameOver = false;
bool bGameWon = false;
bool bGameOverSequenceStarted = false;

void IncrementTimeCounter()
{
	if (bGameOverSequenceStarted)
	{
		// Slow down everything
		if (++slowDownCounter % slowDownRate != 0) return; // Skip this frame

		if (--gameOverFrameIndex < 0)
		{
			SetIsGameOver(true);
		}
	}

	++timeCounter;
}

void SetGameWon(bool bValue)
{
	bGameWon = bValue;
	SetIsGameOver(bValue);
}

void SetIsGameOver(bool bValue)
{
	bIsGameOver = bValue;

	if (bValue)
	{
		PlayMusic("sfx/static.wav", GetMasterVolume());
	}
}

void SetGameOverSequence(bool bValue)
{
	bGameOverSequenceStarted = bValue;
}

void ResetTimeCounter()
{
	timeCounter = 0;
	gameOverFrameIndex = gameOverFrameAmount;
	SetIsGameOver(false);
	SetGameWon(false);
	SetGameOverSequence(false);
}

bool IsGameWon()
{
	return bGameWon;
}

bool IsGameOver()
{
	return bIsGameOver;
}

int GetTimeCounter() { return timeCounter; }