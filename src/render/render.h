#pragma once
#include "../world/world.h"

// Initialize the rendering pipeline
void RenderInit(int width, int height);

// Draw the simulation to the screen
void RenderDraw(World *world);

// Clean up
void RenderDestroy();
