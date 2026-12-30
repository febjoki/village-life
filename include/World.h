#pragma once
#include "Game.h"
void InitWorld(Game&g);
void UpdateWorld(Game&g,float dt);
void DrawWorld(const Game&g);
float TerrainHeight(float x,float z);
