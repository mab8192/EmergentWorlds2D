#pragma once

#include "composition.h"
#include <raylib.h>

typedef struct {
    Composition comp;

    // -- Dynamic State --
    float temperature;
    float velocity_x;
    float velocity_y;

    // Using a boolean flag for chunk sleeping (as discussed!)
    // Assuming you move this flag to a Chunk struct later,
    // but useful on the cell for now if you aren't doing Chunks yet.
    char is_awake;
} Cell;

void CellAddElement(Cell *cell, ElementID id, float amount);
void CellSetElement(Cell *cell, ElementID id);
void CellNormalize(Cell *cell);
