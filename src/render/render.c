#include "render.h"
#include <raylib.h>
#include <stdlib.h>

static Image pixelImage;
static Texture2D pixelTexture;
static Color *colorBuffer = NULL;
static int worldWidth = 0;
static int worldHeight = 0;

void RenderInit(int width, int height) {
    worldWidth = width;
    worldHeight = height;

    colorBuffer = (Color *)malloc(width * height * sizeof(Color));
    // Clear to blank
    for (int i = 0; i < width * height; i++) {
        colorBuffer[i] = BLANK;
    }

    pixelImage.data = colorBuffer;
    pixelImage.width = width;
    pixelImage.height = height;
    pixelImage.mipmaps = 1;
    pixelImage.format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;

    pixelTexture = LoadTextureFromImage(pixelImage);
}

void RenderDraw(World *world) {
    // Instead of drawing thousands of rectangles, we update an image buffer in
    // memory.
    for (int i = 0; i < world->width * world->height; i++) {
        colorBuffer[i] = world->grid[i].comp.result.color;
    }

    // Push the updated image data to the GPU
    UpdateTexture(pixelTexture, colorBuffer);

    // Draw the texture scaled to cover the screen
    Rectangle source = {0, 0, (float)worldWidth, (float)worldHeight};
    Rectangle dest = {0, 0, (float)GetScreenWidth(), (float)GetScreenHeight()};

    DrawTexturePro(pixelTexture, source, dest, (Vector2){0, 0}, 0.0f, WHITE);
}

void RenderDestroy() {
    UnloadTexture(pixelTexture);
    if (colorBuffer)
        free(colorBuffer);
    colorBuffer = NULL;
}
