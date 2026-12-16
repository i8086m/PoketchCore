#include "gx_layers.h"

#include <nitro.h>
#include <nnsys.h>
#include <string.h>

#include "constants/graphics.h"

#include "system.h"
#include "nitro/gx/gx.h"

static int sEngineALayers;
static int sEngineBLayers;


void GXLayers_DisableEngineALayers() {
    sEngineALayers = 0;
}

void GXLayers_EngineAToggleLayers(u8 layerMask, u8 enable) {
    if (enable == 1) {
        if (sEngineALayers & layerMask) {
            return;
        }
    } else {
        if (!(sEngineALayers & layerMask)) {
            return;
        }
    }

    sEngineALayers ^= layerMask;
    GX_SetVisiblePlane(sEngineALayers);
}

void GXLayers_EngineASetLayers(int layers) {
    sEngineALayers = layers;
    GX_SetVisiblePlane(sEngineALayers);
}

void GXLayers_DisableEngineBLayers() {
    sEngineBLayers = 0;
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

void GXLayers_EngineBSetLayers(int layers) {
    sEngineBLayers = layers;
    GXS_SetVisiblePlane(sEngineBLayers);
}

void GXLayers_TurnBothDispOn() {
    GX_DispOn();
    GXS_DispOn();
}

int GXLayers_EngineAGetLayers() {
    return sEngineALayers;
}
