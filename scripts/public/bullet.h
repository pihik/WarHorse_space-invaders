#pragma once

void InitBullets();
void UpdateBullets();
void InstantiatePlayerBullet(float x, float y, float angle, float speed = 3);
void InstantiateEnemyBullet(float x, float y, float angle, float speed);
void CheckBulletCollisions();
void ResetBullets();