
#include "core/nitroblaster/nitroblaster.h"

#include <stdio.h>

#include "core/nitroblaster/sdat/sdat_seqs.h"

void Nitroblaster_PlaySequence(uint32_t seqID) {
    const SeqEvent *sequence = SDAT_GetPoketchSeq(seqID);

    if (sequence == nullptr) {
        printf("Warning: SDAT_GetPoketchSeq returned null for seqID=%d", seqID);
        return;
    }

    for (const SeqEvent *event = sequence; event->name != SEQ_EVENT_ENDS; event++) {
        // i suppose
    }
}
