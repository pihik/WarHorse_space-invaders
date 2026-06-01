#pragma once

void InitTextSprites();
void DrawTextOnScreen(const char* text, int startX, int startY, int spacing, float scale = 1.0f, int duration = 0);
void ResetTextSprites();
void UpdateTimedText();

void* GetLetterSprite(char ch);  // napr. GetLetterSprite('A')
void* GetNumberSprite(char digit);  // napr. GetNumberSprite('5')