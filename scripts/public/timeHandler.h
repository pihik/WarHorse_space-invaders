#pragma once

void IncrementTimeCounter();
void SetGameWon(bool bValue);
void SetIsGameOver(bool bValue);
void SetGameOverSequence(bool bValue);
void ResetTimeCounter();

bool IsGameWon();
bool IsGameOver();
int GetTimeCounter();