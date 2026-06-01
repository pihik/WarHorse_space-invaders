#pragma once

void InitSequencer();
void UpdateAndDrawSequencer();
void InitExplosions();
void Explode(int positionX, int positionY, int duration = 6);
void UpdateAndDrawExplosions();
void ResetSequencer();
void ResetExplosions();