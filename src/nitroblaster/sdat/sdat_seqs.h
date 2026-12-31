#pragma once


#define SEQ_PARAM_NONE (0u)

typedef enum SeqEventName {
    SEQ_EVENT_NOTE, // NoteSequenceEvent
    SEQ_EVENT_REST, // RestSequenceEvent
    SEQ_EVENT_INST, // InstrumentSwitchSequenceEvent
    SEQ_EVENT_VOLM, // TrackVolumeSequenceEvent
    SEQ_EVENT_SPAN, // PanSequenceEvent
    SEQ_EVENT_TMPO, // TempoSequenceEvent
    SEQ_EVENT_MPLY, // MonoPolySequenceEvent
    SEQ_EVENT_PTMN, // PortamentoSequenceEvent
    SEQ_EVENT_PTRN, // PortamentoRangeSequenceEvent
    SEQ_EVENT_VBDP, // VibratoDepthSequenceEvent
    SEQ_EVENT_VBSP, // VibratoSpeedSequenceEvent
    SEQ_EVENT_ENDS, // EndTrackSequenceEvent
} SeqEventName;

typedef struct SeqEvent {
    SeqEventName name;
    uint32_t p0;
    uint32_t p1;
    uint32_t p2;
} SeqEvent;

const SeqEvent *SDAT_GetPoketchSeq(uint32_t soundID);
