#include "composition.h"
#include "element.h"

void CalculateComposition(Composition *comp) {
    // Calculate the resulting properties of the composition

    Element props = {0};

    for (int i = 0; i < MAX_COMPS_PER_CELL; i++) {
        if (comp->ids[i] == ELEM_VOID)
            break;

        Element *e = &BaseElements[comp->ids[i]];
        props.density += e->density * comp->amounts[i];
        props.viscosity += e->viscosity * comp->amounts[i];
        props.friction += e->friction * comp->amounts[i];
        props.color.r += e->color.r * comp->amounts[i];
        props.color.g += e->color.g * comp->amounts[i];
        props.color.b += e->color.b * comp->amounts[i];
        props.color.a += e->color.a * comp->amounts[i];
    }

    comp->result = props;
}