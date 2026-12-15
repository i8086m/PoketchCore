#include <nitro/spi/ARM9/tp.h>


void TP_Init() {
}


void TP_SetCalibrateParam(const TPCalibrateParam *param) {
}

void TP_RequestSamplingAsync() {
}

u32 TP_WaitRawResult(TPData *result) {
    return (u32){0};
}


void TP_RequestAutoSamplingStartAsync(u16 vcount, u16 frequence, TPData samplingBufs[], u16 bufSize) {
}

void TP_RequestAutoSamplingStopAsync() {
}


void TP_WaitBusy(TPRequestCommandFlag command_flgs) {
}


u32 TP_CheckError(TPRequestCommandFlag command) {
    return (u32){0};
}

void TP_GetLatestRawPointInAuto(TPData *result) {
}


u16 TP_GetLatestIndexInAuto() {
    return (u16){0};
}


BOOL TP_GetUserInfo(TPCalibrateParam *calibrate) {
    return (BOOL){0};
}

void TP_GetCalibratedPoint(TPData *disp, const TPData *raw) {
}
