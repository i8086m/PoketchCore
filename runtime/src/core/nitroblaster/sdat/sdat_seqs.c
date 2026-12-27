#include "core/nitroblaster/sdat/sdat_seqs.h"
#include "res/sound/pl_sound_data.naix"


static const SeqEvent SEQ_SE_DP_POKETCH_003[] = {
    {.name = SEQ_EVENT_MPLY, .p0 = 0},
    {.name = SEQ_EVENT_TMPO, .p0 = 150},
    {.name = SEQ_EVENT_INST, .p0 = 0, .p1 = 103},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_NOTE, .p0 = 53, .p1 = 127, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 9},
    {.name = SEQ_EVENT_NOTE, .p0 = 53, .p1 = 50, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 6},
    {.name = SEQ_EVENT_ENDS},
};


static const SeqEvent SEQ_SE_DP_POKETCH_006[] = {
    {.name = SEQ_EVENT_MPLY, .p0 = 0},
    {.name = SEQ_EVENT_TMPO, .p0 = 150},
    {.name = SEQ_EVENT_INST, .p0 = 0, .p1 = 126},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_PTMN, .p0 = 243},
    {.name = SEQ_EVENT_NOTE, .p0 = 62, .p1 = 110, .p2 = 4},
    {.name = SEQ_EVENT_REST, .p0 = 9},
    {.name = SEQ_EVENT_NOTE, .p0 = 73, .p1 = 110, .p2 = 50},
    {.name = SEQ_EVENT_REST, .p0 = 9},
    {.name = SEQ_EVENT_VOLM, .p0 = 124},
    {.name = SEQ_EVENT_REST, .p0 = 12},
    {.name = SEQ_EVENT_VOLM, .p0 = 125},
    {.name = SEQ_EVENT_REST, .p0 = 9},
    {.name = SEQ_EVENT_VOLM, .p0 = 96},
    {.name = SEQ_EVENT_REST, .p0 = 21},
    {.name = SEQ_EVENT_ENDS},
};


static const SeqEvent SEQ_SE_DP_POKETCH_009[] = {
    {.name = SEQ_EVENT_MPLY, .p0 = 0},
    {.name = SEQ_EVENT_TMPO, .p0 = 180},
    {.name = SEQ_EVENT_INST, .p0 = 0, .p1 = 98},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_SPAN, .p0 = 64},
    {.name = SEQ_EVENT_PTRN, .p0 = 12},
    {.name = SEQ_EVENT_VBDP, .p0 = 10},
    {.name = SEQ_EVENT_VBSP, .p0 = 10},
    {.name = SEQ_EVENT_NOTE, .p0 = 99, .p1 = 127, .p2 = 48},
    {.name = SEQ_EVENT_REST, .p0 = 12},
    {.name = SEQ_EVENT_VOLM, .p0 = 60},
    {.name = SEQ_EVENT_REST, .p0 = 12},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_REST, .p0 = 12},
    {.name = SEQ_EVENT_VOLM, .p0 = 60},
    {.name = SEQ_EVENT_REST, .p0 = 12},
    {.name = SEQ_EVENT_NOTE, .p0 = 99, .p1 = 127, .p2 = 48},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_REST, .p0 = 48},
    {.name = SEQ_EVENT_NOTE, .p0 = 99, .p1 = 60, .p2 = 48},
    {.name = SEQ_EVENT_REST, .p0 = 48},
    {.name = SEQ_EVENT_NOTE, .p0 = 99, .p1 = 30, .p2 = 48},
    {.name = SEQ_EVENT_REST, .p0 = 48},
    {.name = SEQ_EVENT_NOTE, .p0 = 99, .p1 = 10, .p2 = 48},
    {.name = SEQ_EVENT_REST, .p0 = 48},
    {.name = SEQ_EVENT_ENDS},
};


static const SeqEvent SEQ_SE_DP_POKETCH_010[] = {
    {.name = SEQ_EVENT_MPLY, .p0 = 0},
    {.name = SEQ_EVENT_TMPO, .p0 = 150},
    {.name = SEQ_EVENT_INST, .p0 = 0, .p1 = 87},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_NOTE, .p0 = 75, .p1 = 100, .p2 = 4},
    {.name = SEQ_EVENT_PTMN, .p0 = 0},
    {.name = SEQ_EVENT_REST, .p0 = 9},
    {.name = SEQ_EVENT_NOTE, .p0 = 75, .p1 = 60, .p2 = 4},
    {.name = SEQ_EVENT_REST, .p0 = 5},
    {.name = SEQ_EVENT_ENDS},
};


static const SeqEvent SEQ_SE_DP_POKETCH_011[] = {
    {.name = SEQ_EVENT_MPLY, .p0 = 0},
    {.name = SEQ_EVENT_TMPO, .p0 = 150},
    {.name = SEQ_EVENT_INST, .p0 = 0, .p1 = 87},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_NOTE, .p0 = 79, .p1 = 127, .p2 = 4},
    {.name = SEQ_EVENT_PTMN, .p0 = 0},
    {.name = SEQ_EVENT_REST, .p0 = 9},
    {.name = SEQ_EVENT_NOTE, .p0 = 79, .p1 = 127, .p2 = 4},
    {.name = SEQ_EVENT_REST, .p0 = 8},
    {.name = SEQ_EVENT_NOTE, .p0 = 76, .p1 = 127, .p2 = 4},
    {.name = SEQ_EVENT_REST, .p0 = 7},
    {.name = SEQ_EVENT_NOTE, .p0 = 72, .p1 = 109, .p2 = 4},
    {.name = SEQ_EVENT_REST, .p0 = 4},
    {.name = SEQ_EVENT_ENDS},
};


static const SeqEvent SEQ_SE_DP_POKETCH_012[] = {
    {.name = SEQ_EVENT_MPLY, .p0 = 0},
    {.name = SEQ_EVENT_TMPO, .p0 = 220},
    {.name = SEQ_EVENT_INST, .p0 = 0, .p1 = 87},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_NOTE, .p0 = 79, .p1 = 127, .p2 = 8},
    {.name = SEQ_EVENT_PTMN, .p0 = 0},
    {.name = SEQ_EVENT_REST, .p0 = 24},
    {.name = SEQ_EVENT_NOTE, .p0 = 74, .p1 = 127, .p2 = 8},
    {.name = SEQ_EVENT_REST, .p0 = 24},
    {.name = SEQ_EVENT_NOTE, .p0 = 79, .p1 = 127, .p2 = 8},
    {.name = SEQ_EVENT_PTMN, .p0 = 0},
    {.name = SEQ_EVENT_REST, .p0 = 24},
    {.name = SEQ_EVENT_NOTE, .p0 = 81, .p1 = 127, .p2 = 8},
    {.name = SEQ_EVENT_REST, .p0 = 8},
    {.name = SEQ_EVENT_ENDS},
};


static const SeqEvent SEQ_SE_DP_POKETCH_013[] = {
    {.name = SEQ_EVENT_MPLY, .p0 = 0},
    {.name = SEQ_EVENT_TMPO, .p0 = 220},
    {.name = SEQ_EVENT_INST, .p0 = 0, .p1 = 87},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_NOTE, .p0 = 79, .p1 = 127, .p2 = 8},
    {.name = SEQ_EVENT_PTMN, .p0 = 0},
    {.name = SEQ_EVENT_REST, .p0 = 24},
    {.name = SEQ_EVENT_NOTE, .p0 = 79, .p1 = 127, .p2 = 8},
    {.name = SEQ_EVENT_REST, .p0 = 24},
    {.name = SEQ_EVENT_NOTE, .p0 = 74, .p1 = 127, .p2 = 8},
    {.name = SEQ_EVENT_REST, .p0 = 24},
    {.name = SEQ_EVENT_NOTE, .p0 = 79, .p1 = 127, .p2 = 8},
    {.name = SEQ_EVENT_REST, .p0 = 24},
    {.name = SEQ_EVENT_NOTE, .p0 = 81, .p1 = 127, .p2 = 7},
    {.name = SEQ_EVENT_REST, .p0 = 24},
    {.name = SEQ_EVENT_NOTE, .p0 = 79, .p1 = 127, .p2 = 7},
    {.name = SEQ_EVENT_REST, .p0 = 24},
    {.name = SEQ_EVENT_NOTE, .p0 = 77, .p1 = 127, .p2 = 7},
    {.name = SEQ_EVENT_REST, .p0 = 7},
    {.name = SEQ_EVENT_ENDS},
};


static const SeqEvent SEQ_SE_DP_POKETCH_014[] = {
    {.name = SEQ_EVENT_MPLY, .p0 = 0},
    {.name = SEQ_EVENT_TMPO, .p0 = 220},
    {.name = SEQ_EVENT_INST, .p0 = 0, .p1 = 87},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_NOTE, .p0 = 79, .p1 = 127, .p2 = 8},
    {.name = SEQ_EVENT_PTMN, .p0 = 0},
    {.name = SEQ_EVENT_REST, .p0 = 24},
    {.name = SEQ_EVENT_NOTE, .p0 = 79, .p1 = 127, .p2 = 8},
    {.name = SEQ_EVENT_REST, .p0 = 24},
    {.name = SEQ_EVENT_NOTE, .p0 = 76, .p1 = 127, .p2 = 8},
    {.name = SEQ_EVENT_REST, .p0 = 24},
    {.name = SEQ_EVENT_NOTE, .p0 = 81, .p1 = 127, .p2 = 8},
    {.name = SEQ_EVENT_REST, .p0 = 24},
    {.name = SEQ_EVENT_NOTE, .p0 = 79, .p1 = 127, .p2 = 7},
    {.name = SEQ_EVENT_REST, .p0 = 24},
    {.name = SEQ_EVENT_NOTE, .p0 = 83, .p1 = 127, .p2 = 7},
    {.name = SEQ_EVENT_REST, .p0 = 24},
    {.name = SEQ_EVENT_NOTE, .p0 = 84, .p1 = 127, .p2 = 12},
    {.name = SEQ_EVENT_REST, .p0 = 12},
    {.name = SEQ_EVENT_ENDS},
};


static const SeqEvent SEQ_SE_DP_BEEP[] = {
    {.name = SEQ_EVENT_MPLY, .p0 = 0},
    {.name = SEQ_EVENT_TMPO, .p0 = 240},
    {.name = SEQ_EVENT_INST, .p0 = 0, .p1 = 103},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_SPAN, .p0 = 63},
    {.name = SEQ_EVENT_NOTE, .p0 = 60, .p1 = 127, .p2 = 8},
    {.name = SEQ_EVENT_REST, .p0 = 12},
    {.name = SEQ_EVENT_NOTE, .p0 = 60, .p1 = 127, .p2 = 15},
    {.name = SEQ_EVENT_REST, .p0 = 15},
    {.name = SEQ_EVENT_ENDS},
};


static const SeqEvent SEQ_SE_DP_DENSI01[] = {
    {.name = SEQ_EVENT_MPLY, .p0 = 0},
    {.name = SEQ_EVENT_TMPO, .p0 = 150},
    {.name = SEQ_EVENT_INST, .p0 = 0, .p1 = 103},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_SPAN, .p0 = 64},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_NOTE, .p0 = 72, .p1 = 110, .p2 = 12},
    {.name = SEQ_EVENT_REST, .p0 = 9},
    {.name = SEQ_EVENT_SPAN, .p0 = 70},
    {.name = SEQ_EVENT_REST, .p0 = 3},
    {.name = SEQ_EVENT_NOTE, .p0 = 79, .p1 = 110, .p2 = 12},
    {.name = SEQ_EVENT_REST, .p0 = 4},
    {.name = SEQ_EVENT_SPAN, .p0 = 59},
    {.name = SEQ_EVENT_REST, .p0 = 3},
    {.name = SEQ_EVENT_SPAN, .p0 = 64},
    {.name = SEQ_EVENT_REST, .p0 = 5},
    {.name = SEQ_EVENT_ENDS},
};


static const SeqEvent SEQ_SE_DP_DENSI04[] = {
    {.name = SEQ_EVENT_MPLY, .p0 = 0},
    {.name = SEQ_EVENT_TMPO, .p0 = 150},
    {.name = SEQ_EVENT_INST, .p0 = 0, .p1 = 103},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_SPAN, .p0 = 64},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_NOTE, .p0 = 72, .p1 = 100, .p2 = 17},
    {.name = SEQ_EVENT_REST, .p0 = 9},
    {.name = SEQ_EVENT_SPAN, .p0 = 70},
    {.name = SEQ_EVENT_REST, .p0 = 7},
    {.name = SEQ_EVENT_SPAN, .p0 = 59},
    {.name = SEQ_EVENT_REST, .p0 = 2},
    {.name = SEQ_EVENT_NOTE, .p0 = 72, .p1 = 100, .p2 = 2},
    {.name = SEQ_EVENT_REST, .p0 = 1},
    {.name = SEQ_EVENT_SPAN, .p0 = 64},
    {.name = SEQ_EVENT_REST, .p0 = 2},
    {.name = SEQ_EVENT_ENDS},
};


static const SeqEvent SEQ_SE_DP_DENSI09[] = {
    {.name = SEQ_EVENT_MPLY, .p0 = 0},
    {.name = SEQ_EVENT_TMPO, .p0 = 150},
    {.name = SEQ_EVENT_INST, .p0 = 0, .p1 = 103},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_SPAN, .p0 = 64},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_NOTE, .p0 = 84, .p1 = 100, .p2 = 12},
    {.name = SEQ_EVENT_REST, .p0 = 9},
    {.name = SEQ_EVENT_SPAN, .p0 = 70},
    {.name = SEQ_EVENT_REST, .p0 = 3},
    {.name = SEQ_EVENT_NOTE, .p0 = 96, .p1 = 100, .p2 = 12},
    {.name = SEQ_EVENT_REST, .p0 = 4},
    {.name = SEQ_EVENT_SPAN, .p0 = 59},
    {.name = SEQ_EVENT_REST, .p0 = 3},
    {.name = SEQ_EVENT_SPAN, .p0 = 64},
    {.name = SEQ_EVENT_REST, .p0 = 5},
    {.name = SEQ_EVENT_NOTE, .p0 = 96, .p1 = 30, .p2 = 12},
    {.name = SEQ_EVENT_REST, .p0 = 12},
    {.name = SEQ_EVENT_NOTE, .p0 = 96, .p1 = 10, .p2 = 12},
    {.name = SEQ_EVENT_REST, .p0 = 12},
    {.name = SEQ_EVENT_ENDS},
};


static const SeqEvent SEQ_SE_DP_DENSI10[] = {
    {.name = SEQ_EVENT_MPLY, .p0 = 0},
    {.name = SEQ_EVENT_TMPO, .p0 = 150},
    {.name = SEQ_EVENT_INST, .p0 = 0, .p1 = 103},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_SPAN, .p0 = 64},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_NOTE, .p0 = 96, .p1 = 100, .p2 = 12},
    {.name = SEQ_EVENT_REST, .p0 = 9},
    {.name = SEQ_EVENT_SPAN, .p0 = 70},
    {.name = SEQ_EVENT_REST, .p0 = 3},
    {.name = SEQ_EVENT_NOTE, .p0 = 96, .p1 = 60, .p2 = 12},
    {.name = SEQ_EVENT_REST, .p0 = 4},
    {.name = SEQ_EVENT_SPAN, .p0 = 59},
    {.name = SEQ_EVENT_REST, .p0 = 3},
    {.name = SEQ_EVENT_SPAN, .p0 = 64},
    {.name = SEQ_EVENT_REST, .p0 = 5},
    {.name = SEQ_EVENT_NOTE, .p0 = 96, .p1 = 30, .p2 = 12},
    {.name = SEQ_EVENT_REST, .p0 = 12},
    {.name = SEQ_EVENT_NOTE, .p0 = 96, .p1 = 10, .p2 = 12},
    {.name = SEQ_EVENT_REST, .p0 = 12},
    {.name = SEQ_EVENT_ENDS},
};


static const SeqEvent SEQ_SE_DP_DENSI11[] = {
    {.name = SEQ_EVENT_MPLY, .p0 = 0},
    {.name = SEQ_EVENT_TMPO, .p0 = 150},
    {.name = SEQ_EVENT_INST, .p0 = 0, .p1 = 102},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_SPAN, .p0 = 64},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_NOTE, .p0 = 45, .p1 = 127, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 6},
    {.name = SEQ_EVENT_NOTE, .p0 = 52, .p1 = 100, .p2 = 8},
    {.name = SEQ_EVENT_REST, .p0 = 3},
    {.name = SEQ_EVENT_SPAN, .p0 = 70},
    {.name = SEQ_EVENT_REST, .p0 = 7},
    {.name = SEQ_EVENT_SPAN, .p0 = 59},
    {.name = SEQ_EVENT_REST, .p0 = 3},
    {.name = SEQ_EVENT_SPAN, .p0 = 64},
    {.name = SEQ_EVENT_ENDS},
};


static const SeqEvent SEQ_SE_DP_DENSI12[] = {
    {.name = SEQ_EVENT_MPLY, .p0 = 0},
    {.name = SEQ_EVENT_TMPO, .p0 = 120},
    {.name = SEQ_EVENT_INST, .p0 = 0, .p1 = 103},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_SPAN, .p0 = 64},
    {.name = SEQ_EVENT_VOLM, .p0 = 127},
    {.name = SEQ_EVENT_NOTE, .p0 = 69, .p1 = 127, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 6},
    {.name = SEQ_EVENT_NOTE, .p0 = 76, .p1 = 126, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 3},
    {.name = SEQ_EVENT_SPAN, .p0 = 70},
    {.name = SEQ_EVENT_REST, .p0 = 3},
    {.name = SEQ_EVENT_NOTE, .p0 = 71, .p1 = 123, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 4},
    {.name = SEQ_EVENT_SPAN, .p0 = 59},
    {.name = SEQ_EVENT_REST, .p0 = 2},
    {.name = SEQ_EVENT_NOTE, .p0 = 78, .p1 = 119, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 1},
    {.name = SEQ_EVENT_SPAN, .p0 = 64},
    {.name = SEQ_EVENT_REST, .p0 = 5},
    {.name = SEQ_EVENT_NOTE, .p0 = 73, .p1 = 115, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 6},
    {.name = SEQ_EVENT_NOTE, .p0 = 80, .p1 = 111, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 6},
    {.name = SEQ_EVENT_NOTE, .p0 = 74, .p1 = 104, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 6},
    {.name = SEQ_EVENT_NOTE, .p0 = 81, .p1 = 98, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 6},
    {.name = SEQ_EVENT_NOTE, .p0 = 76, .p1 = 89, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 6},
    {.name = SEQ_EVENT_NOTE, .p0 = 83, .p1 = 82, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 6},
    {.name = SEQ_EVENT_NOTE, .p0 = 78, .p1 = 73, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 6},
    {.name = SEQ_EVENT_NOTE, .p0 = 85, .p1 = 65, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 6},
    {.name = SEQ_EVENT_NOTE, .p0 = 80, .p1 = 58, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 6},
    {.name = SEQ_EVENT_NOTE, .p0 = 86, .p1 = 52, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 6},
    {.name = SEQ_EVENT_NOTE, .p0 = 81, .p1 = 43, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 6},
    {.name = SEQ_EVENT_NOTE, .p0 = 88, .p1 = 33, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 6},
    {.name = SEQ_EVENT_NOTE, .p0 = 83, .p1 = 25, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 6},
    {.name = SEQ_EVENT_NOTE, .p0 = 90, .p1 = 17, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 6},
    {.name = SEQ_EVENT_NOTE, .p0 = 85, .p1 = 7, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 6},
    {.name = SEQ_EVENT_NOTE, .p0 = 92, .p1 = 1, .p2 = 6},
    {.name = SEQ_EVENT_REST, .p0 = 6},
    {.name = SEQ_EVENT_ENDS},
};


const SeqEvent *SDAT_GetPoketchSeq(uint32_t soundID) {
    switch (soundID) {
        case SEQ_SE_DP_POKETCH_003_sseq: return SEQ_SE_DP_POKETCH_003;
        case SEQ_SE_DP_POKETCH_006_sseq: return SEQ_SE_DP_POKETCH_006;
        case SEQ_SE_DP_POKETCH_009_sseq: return SEQ_SE_DP_POKETCH_009;
        case SEQ_SE_DP_POKETCH_010_sseq: return SEQ_SE_DP_POKETCH_010;
        case SEQ_SE_DP_POKETCH_011_sseq: return SEQ_SE_DP_POKETCH_011;
        case SEQ_SE_DP_POKETCH_012_sseq: return SEQ_SE_DP_POKETCH_012;
        case SEQ_SE_DP_POKETCH_013_sseq: return SEQ_SE_DP_POKETCH_013;
        case SEQ_SE_DP_POKETCH_014_sseq: return SEQ_SE_DP_POKETCH_014;
        case SEQ_SE_DP_BEEP_sseq: return SEQ_SE_DP_BEEP;
        case SEQ_SE_DP_DENSI01_sseq: return SEQ_SE_DP_DENSI01;
        case SEQ_SE_DP_DENSI04_sseq: return SEQ_SE_DP_DENSI04;
        case SEQ_SE_DP_DENSI09_sseq: return SEQ_SE_DP_DENSI09;
        case SEQ_SE_DP_DENSI10_sseq: return SEQ_SE_DP_DENSI10;
        case SEQ_SE_DP_DENSI11_sseq: return SEQ_SE_DP_DENSI11;
        case SEQ_SE_DP_DENSI12_sseq: return SEQ_SE_DP_DENSI12;
        default: return nullptr;
    }
}
