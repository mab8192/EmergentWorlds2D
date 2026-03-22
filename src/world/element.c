#include "element.h"

Element BaseElements[256] = {0};

void ElementsInit(void) {
    // EMPTY
    BaseElements[ELEM_VOID].density = 0.0f;
    BaseElements[ELEM_VOID].viscosity = 1.0f;
    BaseElements[ELEM_VOID].friction = 0.0f;
    BaseElements[ELEM_VOID].color = BLANK;

    // SAND
    BaseElements[ELEM_SAND].density = 2.0f;
    BaseElements[ELEM_SAND].viscosity = 0.0f;
    BaseElements[ELEM_SAND].friction = 0.8f;
    BaseElements[ELEM_SAND].color = YELLOW;

    // WATER
    BaseElements[ELEM_WATER].density = 1.0f;
    BaseElements[ELEM_WATER].viscosity = 1.0f;
    BaseElements[ELEM_WATER].friction = 0.1f;
    BaseElements[ELEM_WATER].color = BLUE;

    // WALL
    BaseElements[ELEM_WALL].density = 1000.0f;
    BaseElements[ELEM_WALL].viscosity = 0.0f;
    BaseElements[ELEM_WALL].friction = 1.0f;
    BaseElements[ELEM_WALL].color = GRAY;
}
