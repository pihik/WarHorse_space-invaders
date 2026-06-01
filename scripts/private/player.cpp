#include "../public/player.h"
#include "../../lib/leetlib.h"
#include "../public/enemy.h"
#include "../public/timeHandler.h"
#include "../public/settings.h"
#include "../public/bullet.h"
#include "../public/sequencer.h"
#include <math.h>

// const variables
const int PLAYER_WIDTH = 50;
const int PLAYER_HEIGHT = 50;
const int PLAYER_START_X = 400;
const int PLAYER_START_Y = 550;
const int PLAYER_START_HEALTH = 3;

// position variables
int playerX = PLAYER_START_X;
int playerY = PLAYER_START_Y;

// base variables
int health = PLAYER_START_HEALTH;
int moveSpeed = 3;

// attack variables
int attackSpeed = 30;
int bulletSpeed = 5;

bool bEnabledMovement = true;
bool bEnabledVerticalMovement = true;
bool bHideMesh = false;
bool bAlive = true;

void* playerSprite = nullptr;
void* collisionSound = nullptr;
void* destroyedSound = nullptr;
void* heartSprite = nullptr;
void* fireSound = nullptr;

void UpdatePlayer()
{
    Movement();
    CollisionCheck();
}

void InitPlayer()
{
    playerSprite = LoadSprite("gfx/Big Invader.png");
    collisionSound = LoadSnd("sfx/peu.aiff");
    destroyedSound = LoadSnd("sfx/8_bit_explosion.aiff");
    heartSprite = LoadSprite("gfx/hearth.png");
    fireSound = LoadSnd("sfx/8_bit_laser.aiff");
}

// Shows Player sprite on certain position and rotation
void DrawPlayer()
{
    if (bHideMesh) return;
    DrawSprite(playerSprite, playerX, playerY, PLAYER_WIDTH, PLAYER_HEIGHT, PI + sin(GetTimeCounter() * 0.1f) * 0.1f, 0xffffffff);
	ShootHandling(); // method where shoot input is handled
}

// shows player health as hearts
void DrawHealth()
{
    for (int i = 0; i < health; ++i)
    {
        int x = 20 + i * 25; // last num = spacing
        int y = 30;
        DrawSprite(heartSprite, x, y, 20, 15);
    }
}

// movement inputs handling
void Movement()
{
    if (!bEnabledMovement) return;

    // Move Left and Right
    if (IsKeyDown(VK_LEFT))  playerX -= moveSpeed;
    if (IsKeyDown(VK_RIGHT)) playerX += moveSpeed;

#pragma region Vertical Movement

    if (bEnabledVerticalMovement)
    {
        if (IsKeyDown(VK_UP))    playerY -= moveSpeed;
        if (IsKeyDown(VK_DOWN))  playerY += moveSpeed;

        if (playerY < PLAYER_HEIGHT) playerY = PLAYER_HEIGHT;
        if (playerY > SCREEN_HEIGHT - PLAYER_HEIGHT) playerY = SCREEN_HEIGHT - PLAYER_HEIGHT;
    }

#pragma endregion

    // Clamps the player position to the screen bounds
    if (playerX < PLAYER_WIDTH) playerX = PLAYER_WIDTH;
    if (playerX > SCREEN_WIDTH - PLAYER_WIDTH) playerX = SCREEN_WIDTH - PLAYER_WIDTH;
}

void ShootHandling()
{
    static int cooldown = 0;

    if (cooldown > 0) --cooldown;
    if (IsKeyDown(VK_SPACE) && cooldown == 0)
    {
        // instantiate bullet at player position and set its angle and speed
        InstantiatePlayerBullet((float)playerX, (float)playerY, 90, bulletSpeed); // 90 degrees for upward direction
        PlaySnd(fireSound, GetMasterVolume());
        cooldown = attackSpeed;
    }
}

void CollisionCheck() // Check for collisions with enemies
{
    bool gotHit = false;
    HandleEnemyCollisions((float)playerX, (float)playerY, PLAYER_WIDTH, PLAYER_HEIGHT, gotHit);

    if (gotHit) // if function sets hit to true, decrease health
    {
        SetHealth(--health);
    }
}

void SetHealth(int amount)
{
    if (!bAlive) return; // Already dead, no need to do anything

    health = (amount < 0) ? 0 : amount; // Ensure health doesn't go below 0
    PlaySnd(collisionSound, 1); // Sound is too quiet, that's why there is not GetMasterVolume());

    if (health == 0)
    {
        bAlive = false;
        Explode(playerX, playerY, 50); // explode animation with duration param
        SetGameOverSequence(true); // play destroy sequence with delays
        bEnabledMovement = false;
        bHideMesh = true;
        PlaySnd(destroyedSound, GetMasterVolume());
    }
}

void ResetPlayer()
{
    playerX = PLAYER_START_X;
    playerY = PLAYER_START_Y;
    health = PLAYER_START_HEALTH;
    bEnabledMovement = true;
    bEnabledVerticalMovement = true;
    bHideMesh = false;
    bAlive = true;
}

void SetVertivalMovement(bool bEnable)
{
    bEnabledVerticalMovement = bEnable;
}

// Getters
int GetPlayerX() { return playerX; }
int GetPlayerY() { return playerY; }
int GetPlayerWidth() { return PLAYER_WIDTH; }
int GetPlayerHeight() { return PLAYER_HEIGHT; }
int GetPlayerAttackSpeed() { return attackSpeed; }
int GetPlayerHealth() { return health; }