#include <nnsys/g3d/kernel.h>


u32 NNS_G3dTexGetRequiredSize(const NNSG3dResTex *pTex) {
    return (u32){0};
}

u32 NNS_G3dTex4x4GetRequiredSize(const NNSG3dResTex *pTex) {
    return (u32){0};
}

void NNS_G3dTexSetTexKey(NNSG3dResTex *pTex, NNSG3dTexKey texKey, NNSG3dTexKey tex4x4Key) {
}

void NNS_G3dTexLoad(NNSG3dResTex *pTex, BOOL exec_begin_end) {
}

void NNS_G3dTexReleaseTexKey(NNSG3dResTex *pTex, NNSG3dTexKey *texKey, NNSG3dTexKey *tex4x4Key) {
}

u32 NNS_G3dPlttGetRequiredSize(const NNSG3dResTex *pTex) {
    return (u32){0};
}

void NNS_G3dPlttSetPlttKey(NNSG3dResTex *pTex, NNSG3dPlttKey plttKey) {
}

void NNS_G3dPlttLoad(NNSG3dResTex *pTex, BOOL exec_begin_end) {
}

NNSG3dPlttKey NNS_G3dPlttReleasePlttKey(NNSG3dResTex *pTex) {
    return (NNSG3dPlttKey){0};
}
