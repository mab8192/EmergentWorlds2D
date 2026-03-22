#include "render/render.h"
#include "world/world.h"
#include <raylib.h>

#define WORLD_WIDTH 300
#define WORLD_HEIGHT 300
#define WINDOW_WIDTH 1200
#define WINDOW_HEIGHT 1200
#define TICK_RATE 30

int main(void) {
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Pixel Simulation - Raylib");
    SetTargetFPS(60);

    ElementsInit();
    World *world = WorldInit(WORLD_WIDTH, WORLD_HEIGHT);
    RenderInit(WORLD_WIDTH, WORLD_HEIGHT);

    // Create a basic hardcoded world state (a floor)
    for (int x = 0; x < WORLD_WIDTH; x++) {
        WorldSetCell(world, x, WORLD_HEIGHT - 10, ELEM_WALL);
    }

    int brushSize = 5;

    double timePerTick = 1.0 / TICK_RATE;
    double accumulator = 0.0;

    while (!WindowShouldClose()) {
        float deltaTime = GetFrameTime();
        accumulator += deltaTime;

        // Input Handling
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON) || IsMouseButtonDown(MOUSE_RIGHT_BUTTON)) {
            Vector2 mousePos = GetMousePosition();

            // Map screen coordinates to simulation coordinates
            float scaleX = (float)WORLD_WIDTH / WINDOW_WIDTH;
            float scaleY = (float)WORLD_HEIGHT / WINDOW_HEIGHT;
            int simX = (int)(mousePos.x * scaleX);
            int simY = (int)(mousePos.y * scaleY);

            ElementID brushMat = IsMouseButtonDown(MOUSE_LEFT_BUTTON) ? ELEM_SAND : ELEM_VOID;
            if (IsKeyDown(KEY_W))
                brushMat = ELEM_WATER;
            if (IsKeyDown(KEY_E))
                brushMat = ELEM_WALL;

            bool addMode = !IsKeyDown(KEY_LEFT_SHIFT); // shift to completely replace

            // Draw a brush stroke
            for (int by = -brushSize; by <= brushSize; by++) {
                for (int bx = -brushSize; bx <= brushSize; bx++) {
                    if (bx * bx + by * by <= brushSize * brushSize) { // basic circle brush

                        if (addMode) {
                            WorldAddCell(world, simX + bx, simY + by, brushMat, 0.5f);
                        } else {
                            WorldSetCell(world, simX + bx, simY + by, brushMat);
                        }
                    }
                }
            }
        }

        // Logic update (Fixed Timestep)
        while (accumulator >= timePerTick) {
            WorldUpdate(world, timePerTick);
            accumulator -= timePerTick;
        }

        // Rendering
        BeginDrawing();
        ClearBackground(RAYWHITE);
        RenderDraw(world);

        DrawText("Left Click: Sand  |  Right Click: Erase", 10, 10, 20, DARKGRAY);
        DrawText("Hold W + Left Click: Water  |  Hold E + Left Click: Wall", 10, 40, 20, DARKGRAY);
        DrawFPS(10, 70);
        EndDrawing();
    }

    RenderDestroy();
    WorldDestroy(world);
    CloseWindow();

    return 0;
}
