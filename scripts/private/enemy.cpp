#include "../public/enemy.h"
#include "../public/timeHandler.h"
#include "../../lib/leetlib.h"
#include "../public/player.h"
#include "../public/sequencer.h"
#include "../public/bullet.h"
#include <math.h>
#include <stdio.h>

struct Enemy
{
    int x, y;
    bool alive;
    int shootCooldown = 0;
};

const int startAmountOfEnemies = 50;
const int minSpriteSize = 10;
const int cooldownTime = 2000;

int remaindAmount = startAmountOfEnemies;

Enemy enemies[startAmountOfEnemies];

void* enemySprite = nullptr;

void InitEnemies()
{
    enemySprite = LoadSprite("gfx/Little Invader.png");

    ResetEnemies();
}

void UpdateAndDrawEnemies() // updates enemies, handles drawing and shooting
{
    for (int i = 0; i < startAmountOfEnemies; ++i)
    {
        if (!enemies[i].alive) continue;

        int xo, yo;
        GetEnemyOffset(i, GetTimeCounter(), xo, yo); // get current offset (sets xo and yo)
        int drawX = enemies[i].x + xo;
        int drawY = enemies[i].y + yo;

        DrawSprite(enemySprite, drawX, drawY, minSpriteSize + (i % 17), minSpriteSize + (i % 17), 0, 0xffffffff);

        // Enemy Shooting
        if (--enemies[i].shootCooldown <= 0 && (rand() % 1000) < 5) // Random shooting
        {
            InstantiateEnemyBullet(drawX, drawY, 270, 2); // 270 = downward, 2 = speed
            enemies[i].shootCooldown = cooldownTime + (rand() % cooldownTime); // random cooldown
        }
    }

    UpdateAndDrawExplosions();
}

// Checks if a given rectangle intersects with any enemy
void HandleEnemyCollisions(float posX, float posY, float objectWidth, float objectHeight, bool& hit)
{
    for (int i = 0; i < startAmountOfEnemies; ++i)
    {
        int xo, yo;
        GetEnemyOffset(i, GetTimeCounter(), xo, yo);

        float enemyX = enemies[i].x + xo;
        float enemyY = enemies[i].y + yo;

        float enemyWidth = minSpriteSize + (i % 17);
        float enemyHeight = minSpriteSize + (i % 17);

        // Bounding Box collision check shorthand:
        bool collisionX = posX + objectWidth / 2 > enemyX - enemyWidth / 2 &&
            enemyX + enemyWidth / 2 > posX - objectWidth / 2;
        bool collisionY = posY + objectHeight / 2 > enemyY - enemyHeight / 2 &&
            enemyY + enemyHeight / 2 > posY - objectHeight / 2;

        // Was overlapped?
        if (collisionX && collisionY)
        {
            KillTheEnemy(i);
            hit = true;

            return;
        }
    }
}

void KillTheEnemy(int index)
{
    int xo, yo;
    GetEnemyOffset(index, GetTimeCounter(), xo, yo);
    Explode(enemies[index].x + xo, enemies[index].y + yo, 50);

    enemies[index].x = -1000;
    enemies[index].y = -1000;
    enemies[index].alive = false;
    DecreaseEnemyRemaindAmount();
}

void GetEnemyOffset(int i, int timeCounter, int& xo, int& yo)
{
    xo = 0;
    yo = 0;

    // n1 controls circular bobbing motion; higher-order i terms create phase offsets per enemy
    int n1 = timeCounter + i*i + i*i*i;

    // n2 controls kamikaze-style downward animation, also using higher-order i terms to desync
    int n2 = timeCounter + i + i*i + i*i*i*3;

#pragma region Animations

    // Rotate around
    if (((n1 >> 6) & 0x7) == 0x7)
    {
        xo += (1 - cos((n1 & 0x7f) / 64.0f * 2.f * PI)) * (20 + (i * i % 9));
        yo += (sin((n1 & 0x7f) / 64.0f * 2.f * PI)) * (20 + (i * i % 9));
    }

    // Move down (Kamikadze Attack)
    if (((n2 >> 8) & 0xf) == 0xf)
    {
        yo += (1 - cos((n2 & 0xff) / 256.0f * 2.f * PI)) * (150 + (i * i % 9));
    }

#pragma endregion

}

void ResetEnemies()
{
    for (int i = 0; i < startAmountOfEnemies; ++i)
    {
        enemies[i].x = (i % 10) * 60 + 120;
        enemies[i].y = (i / 10) * 60 + 70;
        enemies[i].alive = true;

        enemies[i].shootCooldown = rand() % cooldownTime; // Random initial cooldown
    }

    remaindAmount = startAmountOfEnemies;
}

void DecreaseEnemyRemaindAmount()
{
    if (--remaindAmount <= 0 && GetPlayerHealth() > 0) // check player health to prevent multiple game events
    {
        SetGameWon(true);
    }
}