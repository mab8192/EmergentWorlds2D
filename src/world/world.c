#include "world.h"
#include <stdlib.h>

World *WorldInit(int width, int height) {
    World *world = (World *)malloc(sizeof(World));
    world->width = width;
    world->height = height;
    // calloc is critical here to ensure is_awake and dynamic state are 0
    world->grid = (Cell *)calloc(width * height, sizeof(Cell));

    // Fill with empty spaces
    for (int i = 0; i < width * height; i++) {
        CellSetElement(&world->grid[i], ELEM_VOID);
    }

    return world;
}

void WorldDestroy(World *world) {
    if (world) {
        if (world->grid)
            free(world->grid);
        free(world);
    }
}

void WorldSetCell(World *world, int x, int y, ElementID id) {
    if (x < 0 || x >= world->width || y < 0 || y >= world->height)
        return;

    int index = y * world->width + x;
    CellSetElement(&world->grid[index], id);
}

void WorldAddCell(World *world, int x, int y, ElementID id, float amount) {
    if (x < 0 || x >= world->width || y < 0 || y >= world->height)
        return;

    int index = y * world->width + x;
    if (id == ELEM_VOID) {
        CellSetElement(&world->grid[index], ELEM_VOID); // erasing
    } else {
        CellAddElement(&world->grid[index], id, amount);
    }
}

void SwapCells(World *world, int a, int b) {
    Cell temp = world->grid[a];
    world->grid[a] = world->grid[b];
    world->grid[b] = temp;
}

void CalculateCellInteraction(World *world, int a, int b) {
    Cell temp_a = world->grid[a];
    Cell temp_b = world->grid[b];

    // Safety check for walls
    if (temp_a.comp.ids[0] == ELEM_WALL || temp_b.comp.ids[0] == ELEM_WALL)
        return;

    // Mixing factor depends on the average viscosity of both cells.
    float mix_factor = (temp_a.comp.result.viscosity + temp_b.comp.result.viscosity) * 0.25f;

    // If completely solid/immobile, they don't mix, they just perfectly swap
    if (mix_factor <= 0.001f) {
        SwapCells(world, a, b);
        return;
    }

    // Clear both
    CellSetElement(&world->grid[a], ELEM_VOID);
    CellSetElement(&world->grid[b], ELEM_VOID);

    // Cell A is moving into Cell B's location!
    // This means the BULK of Cell A should go to `grid[b]`, and the BULK of
    // Cell B should go to `grid[a]`. The amount transferred (mixed) is governed
    // by mix_factor.
    for (int i = 0; i < MAX_COMPS_PER_CELL; i++) {
        if (temp_a.comp.ids[i] != ELEM_VOID && temp_a.comp.amounts[i] > 0.0f) {
            float mixed_amt = temp_a.comp.amounts[i] * mix_factor;
            float kept_amt = temp_a.comp.amounts[i] - mixed_amt;

            // A's bulk goes to target B
            CellAddElement(&world->grid[b], temp_a.comp.ids[i], kept_amt);
            // The mixed off-splash goes to source A
            CellAddElement(&world->grid[a], temp_a.comp.ids[i], mixed_amt);
        }
    }

    // Add B's components
    for (int i = 0; i < MAX_COMPS_PER_CELL; i++) {
        if (temp_b.comp.ids[i] != ELEM_VOID && temp_b.comp.amounts[i] > 0.0f) {
            float mixed_amt = temp_b.comp.amounts[i] * mix_factor;
            float kept_amt = temp_b.comp.amounts[i] - mixed_amt;

            // B's bulk goes to target A
            CellAddElement(&world->grid[a], temp_b.comp.ids[i], kept_amt);
            // The mixed off-splash goes to source B
            CellAddElement(&world->grid[b], temp_b.comp.ids[i], mixed_amt);
        }
    }
}

void WorldUpdate(World *world, float dt) {
    static int frame = 0;
    frame++;

    // Update cell dynamic properties
    for (int i = 0; i < world->width * world->height; i++) {
        Cell *p = &world->grid[i];
        if (p->comp.ids[0] != ELEM_WALL) {
            p->velocity_y += GRAVITY * dt;
        }
    }

    // Perform swaps/mixing based on dynamic props and neighboring compositions
    for (int y = world->height - 2; y >= 0; y--) {
        int dir = (frame % 2 == 0) ? 1 : -1;
        int start_x = (dir == 1) ? 0 : world->width - 1;
        int end_x = (dir == 1) ? world->width : -1;

        for (int x = start_x; x != end_x; x += dir) {
            int i = y * world->width + x;
            Cell *p = &world->grid[i];
            // NOTE: This is not very cache money of me
            Cell *up = &world->grid[i - world->width];
            Cell *down = &world->grid[i + world->width];
            Cell *left = &world->grid[i - 1];
            Cell *right = &world->grid[i + 1];

            if (p->comp.ids[0] != ELEM_WALL) {
            }
        }
    }
}
