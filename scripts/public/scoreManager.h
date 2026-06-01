#pragma once

void DrawScore();
void IncreaseScore(int points);
void LoadHighScore();
void SaveHighScoreIfHigher();
void ResetScore();
void GenerateHighScoreTable();
void DrawHighScoreTable();

int GetScore();