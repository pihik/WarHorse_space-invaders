#include "../public/textSpritesHandler.h"
#include "../../lib/leetlib.h"
#include <string>

static void* letterSprites[26] = { nullptr }; // A-Z
static void* numberSprites[10] = { nullptr }; // 0-9

static std::string currentMessage;
int currentX = 0, currentY = 0;
int currentSpacing = 0;
float currentScale = 1.0f;
int currentDuration = 0;

void InitTextSprites()
{
    // Load letters A-Z as "gfx/[lowercase]let.png"
    for (char ch = 'A'; ch <= 'Z'; ++ch)
    {
        std::string filename = "gfx/";
        filename += std::tolower(ch);
        filename += "let.png";

        letterSprites[ch - 'A'] = LoadSprite(filename.c_str());
    }

    // Load numbers 0-9 as "gfx/num[digit].png"
    for (char digit = '0'; digit <= '9'; ++digit)
    {
        std::string filename = "gfx/num";
        filename += digit;
        filename += ".png";

        numberSprites[digit - '0'] = LoadSprite(filename.c_str());
    }
}

void UpdateTimedText()
{
    if (currentMessage.empty() || --currentDuration <= 0)
    {
        return;
    }

    DrawTextOnScreen(currentMessage.c_str(), currentX, currentY, currentSpacing, currentScale);
}

void DrawTextOnScreen(const char* text, int startX, int startY, int spacing, float scale, int duration)
{
    int len = strlen(text);
    for (int i = 0; i < len; ++i)
    {
        char ch = text[i];
		if (ch == ' ') continue; // check for space

        void* sprite = isdigit(ch) ? GetNumberSprite(ch) : GetLetterSprite(ch);
		if (!sprite) continue; // skip if no sprite found

        DrawSprite(sprite, startX + i * spacing, startY, 20 * scale, 20 * scale, 0.0f);
    }

    // cache if duration is positive
    if (duration > 0)
    {
        currentMessage = text;
        currentX = startX;
        currentY = startY;
        currentSpacing = spacing;
        currentScale = scale;
        currentDuration = duration;
    }
}

void* GetLetterSprite(char ch)
{
	ch = std::toupper(ch); // Convert to uppercase for indexing
	if (ch < 'A' || ch > 'Z') return nullptr; // Check if character is in range A-Z
	return letterSprites[ch - 'A']; // Return the corresponding sprite
}

void* GetNumberSprite(char digit)
{
    if (digit < '0' || digit > '9') return nullptr;
    return numberSprites[digit - '0'];
}

void ResetTextSprites()
{
    currentMessage.clear();
    currentX = 0;
    currentY = 0;
    currentSpacing = 0;
    currentScale = 1.0f;
    currentDuration = 0;
}