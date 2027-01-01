#include "nitroblaster/nitroblaster.h"
#include "win_audio.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>

#define BUFFER_COUNT 4
#define BUFFER_FRAMES 512

static HWAVEOUT device;
static WAVEHDR headers[BUFFER_COUNT];
static int16_t buffers[BUFFER_COUNT][BUFFER_FRAMES * 2];
static bool prepared[BUFFER_COUNT];

void WinAudio_Init() {
    if (device) return;
    WAVEFORMATEX format = {0};
    format.wFormatTag = WAVE_FORMAT_PCM;
    format.nChannels = 2;
    format.nSamplesPerSec = 44100;
    format.wBitsPerSample = 16;
    format.nBlockAlign = format.nChannels * format.wBitsPerSample / 8;
    format.nAvgBytesPerSec = format.nSamplesPerSec * format.nBlockAlign;
    MMRESULT result = waveOutOpen(&device, WAVE_MAPPER, &format, 0, 0, CALLBACK_NULL);

    RUNTIME_ASSERT(result == MMSYSERR_NOERROR);
    if (result != MMSYSERR_NOERROR) {
        device = nullptr;
        return;
    }

    for (unsigned i = 0; i < BUFFER_COUNT; ++i) {
        headers[i] = (WAVEHDR){0};
        headers[i].lpData = (LPSTR) buffers[i];
        headers[i].dwBufferLength = sizeof(buffers[i]);
        result = waveOutPrepareHeader(device, &headers[i], sizeof(headers[i]));

        RUNTIME_ASSERT(result == MMSYSERR_NOERROR);

        if (result != MMSYSERR_NOERROR) {
            Nitroblaster_Shutdown();
            return;
        }
        prepared[i] = true;
    }
    WinAudio_Update();
}

void WinAudio_Update() {
    if (!device) return;
    for (unsigned i = 0; i < BUFFER_COUNT; ++i) {
        WAVEHDR *header = &headers[i];
        if ((header->dwFlags & WHDR_INQUEUE) != 0) continue;
        Nitroblaster_Render(buffers[i], BUFFER_FRAMES);
        MMRESULT result = waveOutWrite(device, header, sizeof(*header));

        RUNTIME_ASSERT(result == MMSYSERR_NOERROR);

        if (result != MMSYSERR_NOERROR) {
            return;
        }
    }
}

void WinAudio_Shutdown() {
    if (device) {
        waveOutReset(device);
        for (unsigned i = 0; i < BUFFER_COUNT; ++i) {
            if (prepared[i]) waveOutUnprepareHeader(device, &headers[i], sizeof(headers[i]));
            prepared[i] = false;
        }
        waveOutClose(device);
        device = nullptr;
    }
    Nitroblaster_Shutdown();
}
