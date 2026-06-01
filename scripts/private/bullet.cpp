#include "../public/bullet.h"
#include "../../lib/leetlib.h"
#include "../public/enemy.h"
#include "../public/player.h"
#include "../public/settings.h"
#include "../public/scoreManager.h"
#include <math.h>

// to convert degrees to radians for passing degrees as param
#define DEG2RAD(x) ((x) * (PI / 180.0f))

struct Bullet
{
    float x, y, angle, speed;
	Bullet() : x(-1000), y(-1000), angle(0), speed(3) {} // Default constructor initializes to off-screen position
};

const int bulletSize = 10;
const int MAX_BULLETS = 10;
const int MAX_ENEMY_BULLETS = 20;

void* bulletSprite = nullptr;
void* explosionSound = nullptr;

Bullet bullets[MAX_BULLETS];
Bullet enemyBullets[MAX_ENEMY_BULLETS];

// loads sprite and sound
void InitBullets()
{
    bulletSprite = LoadSprite("gfx/bullet.png");
    explosionSound = LoadSnd("sfx/8_bit_explosion.aiff");
}

void UpdateBullets()
{
    for (int i = 0; i < MAX_BULLETS; ++i) // player bullets
    {
        bullets[i].y -= bullets[i].speed;
		DrawSprite(bulletSprite, bullets[i].x, bullets[i].y, bulletSize, bulletSize, bullets[i].angle, 0xffffffff); // white color for player bullets
    }

    for (int i = 0; i < MAX_ENEMY_BULLETS; ++i) // enemy bullets
    {
        enemyBullets[i].y += enemyBullets[i].speed;
        DrawSprite(bulletSprite, enemyBullets[i].x, enemyBullets[i].y, bulletSize, bulletSize, enemyBullets[i].angle, 0xffff0000); // red color for enemy bullets
    }
}

// Instantiate a bullet at given position, angle and speed
void InstantiateEnemyBullet(float x, float y, float angle, float speed)
{
    for (int i = 0; i < MAX_ENEMY_BULLETS; ++i)
    {
        if (enemyBullets[i].y > SCREEN_HEIGHT || enemyBullets[i].y < 0)
        {
            enemyBullets[i].x = x;
            enemyBullets[i].y = y;
            enemyBullets[i].angle = DEG2RAD(angle);
            enemyBullets[i].speed = speed;

            return;
        }
    }
}

// Instantiate a bullet at given position, angle and speed
void InstantiatePlayerBullet(float x, float y, float angle, float speed)
{
    for (int i = 0; i < MAX_BULLETS; ++i)
    {
        if (bullets[i].y < 0) // find an inactive bullet
        {
            bullets[i].x = x;
            bullets[i].y = y;
            bullets[i].angle = DEG2RAD(angle);
            bullets[i].speed = speed;

            return;
        }
    }
}

void CheckBulletCollisions()
{
    for (int i = 0; i < MAX_BULLETS; ++i)
    {
        bool hit = false;
        HandleEnemyCollisions(bullets[i].x, bullets[i].y, bulletSize, bulletSize, hit);

        if (hit)
        {
            bullets[i].y = -1000;
            IncreaseScore(10); // Increase score by 10 for each hit .. maybe make this a parameter later
            PlaySnd(explosionSound, GetMasterVolume()); // enemy destroyed sound
        }
    }

	for (int j = 0; j < MAX_ENEMY_BULLETS; ++j) // checks if enemy bullets hit the player
    {
        float bx = enemyBullets[j].x;
        float by = enemyBullets[j].y;

        float halfSize = bulletSize / 2.0f; // half size for correct collision detection

        // AABB collision with player
        bool collisionX = bx + halfSize > GetPlayerX() - GetPlayerWidth() / 2 &&
            bx - halfSize < GetPlayerX() + GetPlayerWidth() / 2;
        bool collisionY = by + halfSize > GetPlayerY() - GetPlayerWidth() / 2 &&
            by - halfSize < GetPlayerY() + GetPlayerWidth() / 2;

        if (collisionX && collisionY)
        {
            enemyBullets[j].y = -1000; // Move off screen
            SetHealth(GetPlayerHealth() - 1);
        }
    }
}

void ResetBullets()
{
    for (int i = 0; i < MAX_BULLETS; ++i)
    {
        bullets[i].x = -1000;
        bullets[i].y = -1000;
    }

    for (int j = 0; j < MAX_ENEMY_BULLETS; ++j)
    {
        enemyBullets[j].x = -1000;
        enemyBullets[j].y = -1000;
	}
}
