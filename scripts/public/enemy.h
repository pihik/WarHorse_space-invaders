#pragma once

void InitEnemies();
void UpdateAndDrawEnemies();
void HandleEnemyCollisions(float posX, float posY, float objectWidth, float objectHeight, bool& hit);
void GetEnemyOffset(int i, int timeCounter, int& xo, int& yo);
void ResetEnemies();
void KillTheEnemy(int index);
void DecreaseEnemyRemaindAmount();