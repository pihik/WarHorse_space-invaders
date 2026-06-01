#include "../public/settings.h"

float masterVolume = 0.5f;

void SetMasterVolume(float newValue)
{
	masterVolume = (newValue < 0.0f) ? 0.0f : (newValue > 1.0f ? 1.0f : newValue);
}

float GetMasterVolume() { return masterVolume; }