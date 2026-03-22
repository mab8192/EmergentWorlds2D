#pragma once

#include <raylib.h>

typedef unsigned char ElementID; // Assuming < 256 materials

#define ELEM_VOID 0
#define ELEM_SAND 1
#define ELEM_WATER 2
#define ELEM_WALL 3
#define NUM_ELEMENTS 4

typedef struct {
    // -- Mechanics --
    float density;   // Gravity response & displacement (0.0 = void -> 1.0+)
    float viscosity; // 0 = gas, 1 = solid
    float friction;  // Resistance applied to adjacent moving cells

    // TODO: Add more properties (thermal, durability, electromagnetic, etc.)

    // -- Visuals --
    Color color; // base color for rendering
} Element;

extern Element BaseElements[256];

void ElementsInit(void);
