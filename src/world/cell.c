#include "cell.h"
#include "element.h"

void CellAddElement(Cell *cell, ElementID id, float amount) {
    if (id == ELEM_VOID || amount <= 0.0f)
        return;

    // 1. Check if the element is already in the cell
    for (int i = 0; i < MAX_COMPS_PER_CELL; i++) {
        if (cell->comp.ids[i] == id) {
            cell->comp.amounts[i] += amount;
            CellNormalize(cell);
            return;
        }
    }

    // 2. Element not in cell, find an empty slot or replace the smallest
    int best_slot = -1;
    float smallest_amount = 9999.0f;

    for (int i = 0; i < MAX_COMPS_PER_CELL; i++) {
        if (cell->comp.ids[i] == ELEM_VOID || cell->comp.amounts[i] <= 0.0f) {
            best_slot = i;
            break; // found empty slot
        }
        if (cell->comp.amounts[i] < smallest_amount) {
            smallest_amount = cell->comp.amounts[i];
            best_slot = i;
        }
    }

    if (best_slot != -1) {
        cell->comp.ids[best_slot] = id;
        cell->comp.amounts[best_slot] = amount;
    }

    CellNormalize(cell);
}

void CellNormalize(Cell *cell) {
    float total = 0.0f;
    for (int i = 0; i < MAX_COMPS_PER_CELL; i++)
        total += cell->comp.amounts[i];
    if (total > 1.0f) {
        float scale = 1.0f / total;
        for (int i = 0; i < MAX_COMPS_PER_CELL; i++)
            cell->comp.amounts[i] *= scale;
    }

    CalculateComposition(&cell->comp);
}

// Helper to quickly fill a cell with 100% of an element
void CellSetElement(Cell *cell, ElementID id) {
    for (int i = 0; i < MAX_COMPS_PER_CELL; i++) {
        cell->comp.ids[i] = ELEM_VOID;
        cell->comp.amounts[i] = 0.0f;
    }
    cell->comp.ids[0] = id;
    cell->comp.amounts[0] = (id == ELEM_VOID) ? 0.0f : 1.0f;
    CalculateComposition(&cell->comp);
}
