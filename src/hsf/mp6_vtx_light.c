/* See mp6_vtx_light.h. */
#include "game/hu3d.h"
#include <string.h>

#include "mp6_vtx_light.h"

static unsigned char litF[HU3D_MODEL_MAX];

void mp6_vtx_light_set(int model, int on)
{
    if (model >= 0 && model < HU3D_MODEL_MAX) {
        litF[model] = on != 0;
    }
}

void mp6_vtx_light_clear(void)
{
    memset(litF, 0, sizeof(litF));
}

int mp6_vtx_light_get(int model)
{
    return model >= 0 && model < HU3D_MODEL_MAX && litF[model];
}
