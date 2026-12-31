#include "platinum/sound_playback.h"

#include <stdio.h>

#include "platinum/pokemon.h"
#include "nitroblaster/nitroblaster.h"
#include "platinum/enums/species.h"
#include "sound/pl_sound_data.naix"



static bool Sound_Impl_IsShayminSkyForm(uint16_t species, uint8_t form) {
    if (species == SPECIES_SHAYMIN) {
        if (form == 1) {
            return true;
        }
    }
    if (species == shaymin_forms_sky_cry_swar) {
        return true;
    }
    return false;
}


void Sound_PlayEffect(uint16_t seqID) {
    Nitroblaster_PlaySequence(seqID);
}

void Sound_PlayPokemonCry(uint16_t species, uint8_t form) {
    uint16_t waveID = species;
    if (Sound_Impl_IsShayminSkyForm(species, form) == true) {
        waveID = shaymin_forms_sky_cry_swar;
    }

    if (waveID != shaymin_forms_sky_cry_swar) {
        if (waveID > MAX_SPECIES || waveID == SPECIES_NONE) {
            waveID = bulbasaur_cry_swar;
        }
    }

    Sound_StopPokemonCries();
    printf("Sound_PlayPokemonCry called: not implemented\n");
    // TODO Implement
}

void Sound_StopPokemonCries() {
    // TODO Implement
}

bool Sound_IsPokemonCryPlaying() {
    // TODO Implement
    return false;
}
