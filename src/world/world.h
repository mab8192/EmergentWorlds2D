#pragma once

#include "cell.h"
#include <raylib.h>
#include <stdbool.h>
#include <stdint.h>

#define GRAVITY 9.8f

typedef struct {
    int width;
    int height;
    Cell *grid;
} World;

// Initialize the simulation grid
World *WorldInit(int width, int height);

// Clean up memory
void WorldDestroy(World *world);

// Core physics/simulation tick
void WorldUpdate(World *world, float dt);

// Helper to set a cell (replace entirely)
void WorldSetCell(World *world, int x, int y, ElementID id);

// Helper to add matter to a cell (mix)
void WorldAddCell(World *world, int x, int y, ElementID id, float amount);
