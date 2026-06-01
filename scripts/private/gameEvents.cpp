#include "../public/gameEvents.h"
#include "../../lib/leetlib.h"
#include "../public/textSpritesHandler.h"
#include "../public/timeHandler.h"
#include "../public/player.h"
#include <stdio.h>

// TODO: upgrade spawn events

int eventTimes[] = { 2500, 4000, 0 }; // 0 means end
int eventIndex = 0;

bool bEventInitialized = false;
int messageTimer = 0;

void UpdateGameState()
{
	int currentTime = GetTimeCounter();

	// Check if it's time for the next event
	if (eventTimes[eventIndex] != 0 && currentTime >= eventTimes[eventIndex])
	{
		if (!bEventInitialized)
		{
			TriggerEvent(eventIndex);
			bEventInitialized = true;
		}
	}
	else if (eventTimes[eventIndex] != 0 && currentTime < eventTimes[eventIndex])
	{
		// reset the event initialization
		bEventInitialized = false;
	}
}

void TriggerEvent(int index)
{
	switch (index)
	{
		case 0:
			DrawTextOnScreen("ENGINE BROKEN", 20, 500, 15, 0.5f, 200);
			SetVertivalMovement(false);
			break;

		case 1:
			DrawTextOnScreen("ENGINE FIXED", 20, 500, 15, 0.5f, 200);
			SetVertivalMovement(true);
			break;

		default:
			break;
	}

	// Prepare for next event
	++eventIndex;
}

void ResetGameState()
{
	messageTimer = 0;
}