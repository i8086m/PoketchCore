#include <stdlib.h>
#include <math.h>
#include <limits.h>

#include "nitroblaster/sdat/sdat_seqs.h"
#include "nitroblaster/sdat/sdat_instruments.h"
#include "nitroblaster/sdat/sdat_waves.h"
#include "platinum/heap.h"

#define NB_RATE 44100
#define NB_PLAYERS 8
#define NB_VOICES 16
#define NB_TICKS_PER_BEAT 48.0

typedef struct {
    const SWave *source;
    int16_t *samples;
    unsigned count;
    unsigned loop;
} DecodedWave;

typedef enum { ENV_ATTACK, ENV_DECAY, ENV_SUSTAIN, ENV_RELEASE } EnvStage;

typedef struct {
    bool active;
    unsigned owner;
    const SoundInstrument *instrument;
    DecodedWave *wave;
    double position, step, phase;
    int envelope, attack, decay, release, sustain, velocity;
    double gain, left, right, base_step, control_clock, lfo_phase;
    double glide_start, glide_ticks, age_ticks;
    unsigned note;
    double remaining_ticks;
    uint16_t noise;
    EnvStage stage;
} Voice;

typedef struct {
    const SeqEvent *event;
    bool active;
    uint32_t instrument;
    unsigned tempo, volume, pan, bend_range, depth, speed;
    int bend;
    bool note_wait;
    double wait;
} Player;

static DecodedWave waves[2];
static Voice voices[NB_VOICES];
static Player players[NB_PLAYERS];
static bool initialized;

static const int step_table[89] = {
    7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45,
    50, 55, 60, 66, 73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209,
    230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658, 724, 796,
    876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272,
    2499, 2749, 3024, 3327, 3660, 4026, 4428, 4871, 5358, 5894, 6484,
    7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818,
    18500, 20350, 22385, 24623, 27086, 29794, 32767
};
static const int index_table[8] = {-1, -1, -1, -1, 2, 4, 6, 8};

static int clamp_int(int value, int lo, int hi) {
    return value < lo ? lo : value > hi ? hi : value;
}

static int unsigned_u7(uint32_t value) {
    return value > 127u ? 127 : (int) value;
}

static void decode_wave(DecodedWave *out, uint32_t id) {
    const SWave *wave = SDAT_GetPoketchSWave(id);
    if (!wave || wave->type != WaveTypeADPCM || !wave->rawWaveData ||
        !wave->totalLength || wave->totalLength > (UINT_MAX - 1) / 8)
        return;
    unsigned count = (wave->totalLength - 1) * 8;
    if (!count) return;
    int16_t *samples = Heap_Alloc(count * sizeof(*samples));
    if (!samples) return;
    uint32_t header = wave->rawWaveData[0];
    int predictor = (int16_t) (header & 0xffff);
    int index = clamp_int((int) ((header >> 16) & 0x7fu), 0, 88);
    for (unsigned i = 0; i < count; ++i) {
        unsigned nibble = (wave->rawWaveData[1 + i / 8] >> ((i % 8) * 4)) & 15;
        int step = step_table[index];
        int diff = step >> 3;
        if (nibble & 1) diff += step >> 2;
        if (nibble & 2) diff += step >> 1;
        if (nibble & 4) diff += step;
        predictor = clamp_int(predictor + ((nibble & 8) ? -diff : diff), -32768, 32767);
        index = clamp_int(index + index_table[nibble & 7], 0, 88);
        samples[i] = (int16_t) predictor;
    }
    out->source = wave;
    out->samples = samples;
    out->count = count;
    out->loop = wave->loopOffset ? (wave->loopOffset - 1) * 8 : 0;
    if (out->loop >= count) out->loop = 0;
}

void Nitroblaster_Init() {
    if (initialized) return;
    // Will alloc 6016 bytes
    decode_wave(&waves[0], 0);
    // Will alloc 8192 bytes
    decode_wave(&waves[1], 5);
    initialized = true;
}

void Nitroblaster_Shutdown() {
    for (unsigned i = 0; i < 2; ++i) {
        Heap_Free(waves[i].samples);
        waves[i] = (DecodedWave){0};
    }
    for (unsigned i = 0; i < NB_VOICES; ++i) voices[i] = (Voice){0};
    for (unsigned i = 0; i < NB_PLAYERS; ++i) players[i] = (Player){0};
    initialized = false;
}

void Nitroblaster_PlaySequence(uint32_t seqID) {
    const SeqEvent *events = SDAT_GetPoketchSeq(seqID);
    if (!events) return;
    Nitroblaster_Init();
    unsigned slot = 0;
    while (slot < NB_PLAYERS && players[slot].active) ++slot;
    if (slot == NB_PLAYERS) {
        slot = 0;
        for (unsigned i = 0; i < NB_VOICES; ++i)
            if (voices[i].active && voices[i].owner == slot) voices[i].active = false;
    }
    players[slot] = (Player){
        .event = events, .active = true, .tempo = 120,
        .volume = 127, .pan = 64, .instrument = UINT_MAX,
        .bend_range = 2, .speed = 16, .note_wait = true
    };
}

static int attenuation(unsigned value) {
    if (!value) return -32768;
    if (value >= 127) return 0;
    return (int) (400.0 * log10(value / 127.0));
}

static int attack_rate(unsigned rate) {
    static const unsigned char fast[19] = {
        0, 1, 5, 14, 26, 38, 51, 63, 73, 84, 92, 100, 109, 116, 123, 127, 132, 137, 143
    };
    if (rate > 127) rate = 127;
    int bounded_rate = (int) rate;
    return bounded_rate >= 109 ? fast[127 - bounded_rate] : 255 - bounded_rate;
}

static int envelope_rate(unsigned rate) {
    if (rate >= 127) return 65535;
    int bounded_rate = (int) rate;
    if (bounded_rate == 126) return 15360;
    if (bounded_rate < 50) return bounded_rate * 2 + 1;
    return 7680 / (126 - bounded_rate);
}

static void update_voice_control(Voice *v) {
    if (v->stage == ENV_ATTACK) {
        v->envelope = -(((-v->envelope) * v->attack) >> 8);
        if (!v->envelope) v->stage = ENV_DECAY;
    } else if (v->stage == ENV_DECAY) {
        v->envelope -= v->decay;
        if (v->envelope <= v->sustain) {
            v->envelope = v->sustain;
            v->stage = ENV_SUSTAIN;
        }
    } else if (v->stage == ENV_RELEASE) {
        v->envelope -= v->release;
        if (v->envelope <= -92544) {
            v->active = false;
            v->gain = 0;
            return;
        }
    }
    Player *p = &players[v->owner];
    int volume = (v->envelope >> 7) + attenuation(v->velocity) + attenuation(p->volume);
    v->gain = volume <= -723 ? 0 : pow(10.0, volume / 200.0);
    double pitch = p->bend * (double) p->bend_range / 128.0;
    if (v->glide_ticks > 0 && v->age_ticks < v->glide_ticks)
        pitch += v->glide_start * (1.0 - v->age_ticks / v->glide_ticks);
    if (p->depth) {
        pitch += sin(v->lfo_phase) * p->depth / 128.0;
        v->lfo_phase += p->speed * (6.283185307179586 / 512.0);
        if (v->lfo_phase >= 6.283185307179586) v->lfo_phase = fmod(v->lfo_phase, 6.283185307179586);
    }
    v->step = v->base_step * pow(2.0, pitch / 12.0);
}

static void start_note(unsigned owner, Player *p, const SeqEvent *event) {
    const SoundInstrument *inst = SDAT_GetPoketchInstrument(p->instrument);
    if (!inst || !event->p2) return;
    DecodedWave *wave = nullptr;
    if (inst->type == NoteType_PCM) {
        for (unsigned i = 0; i < 2; ++i)
            if (waves[i].source && waves[i].samples &&
                ((inst->waveID == 0 && i == 0) || (inst->waveID == 5 && i == 1)))
                wave = &waves[i];
        if (!wave) return;
    }
    unsigned slot = 0;
    while (slot < NB_VOICES && voices[slot].active) ++slot;
    if (slot == NB_VOICES) {
        slot = 0;
        for (unsigned i = 1; i < NB_VOICES; ++i)
            if (voices[i].gain < voices[slot].gain) slot = i;
    }
    double pitch = pow(2.0, ((double) event->p0 - inst->baseNote) / 12.0);
    int pan = clamp_int((int) p->pan + (int) inst->pan - 64, 0, 127);
    Voice *v = &voices[slot];
    double base_step = wave ? wave->source->sampleRate * pitch / NB_RATE :
                           440.0 * pow(2.0, ((double) event->p0 - 69.0) / 12.0) / NB_RATE;
    if (inst->type == NoteType_PSG_WHITE_NOISE) base_step *= 8;
    *v = (Voice){
        .active = true, .owner = owner, .instrument = inst, .wave = wave,
        .base_step = base_step, .step = base_step, .envelope = -92544,
        .attack = attack_rate(inst->attack), .decay = envelope_rate(inst->decay),
        .release = envelope_rate(inst->release), .sustain = attenuation(inst->sustain) * 128,
        .left = (127 - pan) / 127.0, .right = pan / 127.0,
        .velocity = unsigned_u7(event->p1),
        .remaining_ticks = event->p2, .noise = 0x7fff, .stage = ENV_ATTACK,
        .control_clock = 1, .note = event->p0
    };
}

static void advance_player(unsigned slot) {
    Player *p = &players[slot];

    for (unsigned n = 0; n < 1024 && p->active && p->wait <= 0; ++n) {
        const SeqEvent *e = p->event++;
        switch (e->name) {
            case SEQ_EVENT_NOTE:
                start_note(slot, p, e);
                if (p->note_wait) p->wait += e->p2;
                break;
            case SEQ_EVENT_REST: p->wait += e->p0;
                break;
            case SEQ_EVENT_INST: p->instrument = e->p1;
                break;
            case SEQ_EVENT_VOLM: p->volume = unsigned_u7(e->p0);
                break;
            case SEQ_EVENT_SPAN: p->pan = unsigned_u7(e->p0);
                break;
            case SEQ_EVENT_TMPO: if (e->p0) p->tempo = e->p0;
                break;
            case SEQ_EVENT_MPLY: p->note_wait = (e->p0 & 1) != 0;
                break;
            case SEQ_EVENT_PTMN: p->bend = (int) (e->p0 & 255u);
                if (p->bend >= 128) p->bend -= 256;
                break;
            case SEQ_EVENT_PTRN: p->bend_range = e->p0 & 255;
                break;
            case SEQ_EVENT_VBDP: p->depth = e->p0 & 127;
                break;
            case SEQ_EVENT_VBSP: p->speed = e->p0 & 127;
                break;
            case SEQ_EVENT_ENDS: p->active = false;
                break;
            default: break;
        }
    }
}

static double voice_sample(Voice *v) {
    if (v->control_clock >= 1.0) {
        v->control_clock -= 1.0;
        update_voice_control(v);
        if (!v->active) return 0;
    }
    v->control_clock += 192.0 / NB_RATE;
    double sample = 0;
    if (v->wave) {
        DecodedWave *w = v->wave;
        if (v->position >= w->count) {
            if (!w->source->isLooped) {
                v->active = false;
                return 0;
            }
            v->position = w->loop + fmod(v->position - w->loop, w->count - w->loop);
        }
        unsigned i = (unsigned) v->position;
        unsigned next = i + 1 < w->count ? i + 1 : w->source->isLooped ? w->loop : i;
        double frac = v->position - i;
        sample = w->samples[i] + (w->samples[next] - w->samples[i]) * frac;
        v->position += v->step;
    } else {
        if (v->instrument->type == NoteType_PSG_SQUARE_WAVE) {
            double duty = (v->instrument->waveID + 1) / 8.0;
            sample = v->phase < duty ? 32767 : -32767;
        } else {
            sample = (v->noise & 1) ? 32767 : -32767;
        }
        v->phase += v->step;
        while (v->phase >= 1.0) {
            v->phase -= 1.0;
            if (v->instrument->type == NoteType_PSG_WHITE_NOISE) {
                unsigned bit = (v->noise ^ (v->noise >> 1)) & 1;
                v->noise = (v->noise >> 1) | (bit << 14);
            }
        }
    }
    return sample * v->gain * 0.5;
}

void Nitroblaster_Render(int16_t *stereo, unsigned frames) {
    for (unsigned frame = 0; frame < frames; ++frame) {
        for (unsigned i = 0; i < NB_PLAYERS; ++i) {
            if (!players[i].active) continue;
            advance_player(i);
        }
        double left = 0, right = 0;
        for (unsigned i = 0; i < NB_VOICES; ++i) {
            Voice *v = &voices[i];
            if (!v->active) continue;
            double ticks = players[v->owner].tempo * NB_TICKS_PER_BEAT / (60.0 * NB_RATE);
            if (v->stage != ENV_RELEASE && v->remaining_ticks <= 0) v->stage = ENV_RELEASE;
            double sample = voice_sample(v);
            left += sample * v->left;
            right += sample * v->right;
            v->remaining_ticks -= ticks;
            v->age_ticks += ticks;
        }
        for (unsigned i = 0; i < NB_PLAYERS; ++i)
            if (players[i].active)
                players[i].wait -= players[i].tempo * NB_TICKS_PER_BEAT / (60.0 * NB_RATE);
        stereo[frame * 2] = (int16_t) fmax(-32768, fmin(32767, left));
        stereo[frame * 2 + 1] = (int16_t) fmax(-32768, fmin(32767, right));
    }
}
