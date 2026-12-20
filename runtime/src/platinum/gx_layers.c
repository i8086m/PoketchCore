#include "gx_layers.h"

#include <nitro.h>

#include "nitro/gx/gx.h"

static int sEngineBLayers;


void GXLayers_DisableEngineBLayers() {
    sEngineBLayers = 0;
    GXS_SetVisiblePlane(sEngineBLayers);
}

void GXLayers_EngineBToggleLayers(u8 layerMask, u8 enable) {
    if (enable == 1) {
        if (sEngineBLayers & layerMask) {
            return;
        }
    } else {
        if (!(sEngineBLayers & layerMask)) {
            return;
        }
    }

    sEngineBLayers ^= layerMask;
    GXS_SetVisiblePlane(sEngineBLayers);
}
