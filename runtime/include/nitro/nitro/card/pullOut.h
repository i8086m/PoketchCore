#ifndef NITRO_CARD_PULLOUT_H_
#define NITRO_CARD_PULLOUT_H_

#if defined(__cplusplus)
extern  "C"
{
#endif

typedef BOOL (*CARDPulledOutCallback) ();

void CARD_InitPulledOutCallback();

#ifdef SDK_ARM9
    void CARD_SetPulledOutCallback(CARDPulledOutCallback callback);
#endif

#ifdef SDK_ARM9
    void CARD_TerminateForPulledOut();
#endif

#ifdef SDK_ARM9
    void CARD_PulledOutCallbackProc();
#endif

#ifdef SDK_ARM9
    void CARD_CheckPulledOut();
#endif

BOOL CARD_IsPulledOut();
BOOL CARD_IsCardIreqLo();
BOOL CARD_CompareCardID();

#ifdef SDK_ARM7
    void CARD_CheckPullOut_Polling(void);
#endif

#if defined(__cplusplus)
}
#endif

#endif
