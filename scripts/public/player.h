#pragma once

void UpdatePlayer();
void Movement();
void DrawPlayer();
void CollisionCheck();
void InitPlayer();
void DrawHealth();
void ShootHandling();
void SetHealth(int amount);
void ResetPlayer();
void SetVertivalMovement(bool bEnable);

int GetPlayerX();
int GetPlayerY();
int GetPlayerWidth();
int GetPlayerHeight();
int GetPlayerAttackSpeed();
int GetPlayerHealth();