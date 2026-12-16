#include "game_overlay.h"

#include "../../../system/src/applications/poketch/digital_watch/main.c"


#include <stdio.h>

// Used by poketch apps (PoketchSystem_LoadApp) and poketch_unavailable
void Overlay_LoadByID(FSOverlayID overlayID, int dummy) {
    printf("Overlay_LoadByID called! Using naive implementation for now\n");
    NitroStaticInit(); // Register the app
}


void Overlay_UnloadByID(FSOverlayID overlayID) {
    printf("Overlay_UnloadByID called: Using noop for now\n");
}
