#include "platinum/gx_layers.h"

#include "nitro/nitro.h"

#include "rocket/rocket_state.h"
#include "nitro/gx/gx.h"



void GXLayers_DisableEngineBLayers() {
    GXS_SetVisiblePlane(0);
}

void GXLayers_EngineBToggleLayers(uint8_t layerMask, uint8_t enable) {
    if (enable == 1) {
        if (rocketGraphicsState.visiblePlanes & layerMask) {
            return;
        }
    }

    GXS_SetVisiblePlane(rocketGraphicsState.visiblePlanes ^ layerMask);
}
