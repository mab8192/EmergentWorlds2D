#pragma once

#include "element.h"

// Define how many unique substances can share the exact same pixel
#define MAX_COMPS_PER_CELL 4

typedef struct {
    ElementID ids[MAX_COMPS_PER_CELL]; // The IDs of the elements in this cell
    float amounts[MAX_COMPS_PER_CELL]; // How much of each element (e.g., 0.0
                                       // to 1.0)

    Element result; // The resulting "element" after considering all properties
                    // of the composition
} Composition;

void CalculateComposition(Composition *comp);
