#include "sound_playback.h"

#include <stdio.h>

#include "constants/species.h"
#include "res/sound/pl_sound_data.naix"


static BOOL Sound_Impl_IsShayminSkyForm(u16 species, u8 form) {
    if (species == SPECIES_SHAYMIN) {
        if (form == 1) {
            return TRUE;
        }
    }
    if (species == shaymin_forms_sky_cry_swar) {
        return TRUE;
    }
    return FALSE;
}


BOOL Sound_PlayEffect(u16 seqID) {
    // TODO Implement
    //BOOL result = Sound_PlaySequence(seqID);
    printf("Sound_PlayEffect called: not implemented. Requested sequence id: %d\n", seqID);
    BOOL result = TRUE;
    return result;
}

BOOL Sound_PlayPokemonCry(u16 species, u8 form) {
    BOOL success;

    u16 waveID = species;
    if (Sound_Impl_IsShayminSkyForm(species, form) == TRUE) {
        waveID = shaymin_forms_sky_cry_swar;
    }

    if (waveID != shaymin_forms_sky_cry_swar) {
        if (waveID > MAX_SPECIES || waveID == SPECIES_NONE) {
            waveID = bulbasaur_cry_swar;
        }
    }

    Sound_StopPokemonCries();

    // TODO Implement
    printf("Sound_PlayPokemonCry called: not implemented\n");
    //success = Sound_PlayWave(waveID);
    success = TRUE;

    return success;
}

void Sound_StopPokemonCries() {
    // TODO Implement
    printf("Sound_StopPokemonCries called: not implemented\n");
}

BOOL Sound_IsPokemonCryPlaying() {
    // TODO Implement
    printf("Sound_IsPokemonCryPlaying called: not implemented\n");
    return TRUE;
}
