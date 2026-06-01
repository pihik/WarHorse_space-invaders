#include "../public/sequencer.h"
#include "../public/timeHandler.h"
#include "../../lib/leetlib.h"
#include <stdio.h>

struct Explosion
{
    float x, y;
    int frame;
    int startTime;
    int duration; // total lifetime in ticks
    bool active;
};

const int explosionAmount = 20; // Maximum number of simultaneous explosions

Explosion explosions[explosionAmount];

void* explosionFrames[6];

void InitSequencer()
{
    InitExplosions();
}

void UpdateAndDrawSequencer()
{
    UpdateAndDrawExplosions();
}

void InitExplosions()
{
	for (int i = 0; i < 6; ++i) // loads all explosion sprites
    {
        char filename[64];
        sprintf(filename, "gfx/sequences/explosion/explosion%d.png", i + 1);
        explosionFrames[i] = LoadSprite(filename);
    }

    ResetExplosions();
}

void Explode(int positionX, int positionY, int duration)
{
    for (int i = 0; i < explosionAmount; ++i)
    {
        if (!explosions[i].active) // init if not active
        {
            explosions[i].x = positionX;
            explosions[i].y = positionY;
            explosions[i].frame = 0;
            explosions[i].startTime = GetTimeCounter();
            explosions[i].duration = duration;
            explosions[i].active = true;

            break;
        }
    }
}

// Updating explosions depending on their lifetime
void UpdateAndDrawExplosions()
{
    int currentTime = GetTimeCounter();

    for (int i = 0; i < explosionAmount; ++i)
    {
        if (!explosions[i].active)
        {
            continue;
        }

        int elapsedTime = currentTime - explosions[i].startTime;

        if (elapsedTime >= explosions[i].duration) // Explosion finished
        {
            explosions[i].x = -1000;
            explosions[i].y = -1000;
            explosions[i].active = false;
            continue;
        }

        int totalFrames = 6;

        // Calculate which frame to show based on % of lifetime
        float progress = (float)elapsedTime / explosions[i].duration;
        int frameIndex = (int)(progress * totalFrames);
        if (frameIndex >= totalFrames) frameIndex = totalFrames - 1;

        DrawSprite(explosionFrames[frameIndex], explosions[i].x, explosions[i].y, 128, 128);
    }
}

void ResetSequencer()
{
    ResetExplosions();
}

void ResetExplosions()
{
    for (int i = 0; i < explosionAmount; ++i)
    {
        explosions[i].x = -1000; // off-screen
        explosions[i].y = -1000;
        explosions[i].active = false;
        explosions[i].frame = 0;
        explosions[i].startTime = 0;
        explosions[i].duration = 6;
    }
}
