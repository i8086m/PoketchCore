#include <stdio.h>
#include <nitro/g2d/g2d_OAM.h>

#include "nitro/gx.h"

#define NUM_HW_OAM_AFFINE 32 // Used: 6
#define NUM_HW_OAM_ATTR 128 // Used: 17

typedef struct NNSG2dOAMManageArea {
    const uint16_t fromIdx;
    const uint16_t toIdx;
    uint16_t currentIdx;
} NNSG2dOAMManageArea;

static NNSG2dOAMManageArea managedAttrArea = {
    .fromIdx = 0,
    .toIdx = NUM_HW_OAM_ATTR - 1,
    .currentIdx = 0
};

static NNSG2dOAMManageArea managedAffineArea = {
    .fromIdx = 0,
    .toIdx = NUM_HW_OAM_AFFINE - 1,
    .currentIdx = 0
};

static GXOamAttr attributeOamBuffer[NUM_HW_OAM_ATTR];

static uint16_t getCapacity(const NNSG2dOAMManageArea *pArea) {
    return pArea->toIdx + 1 - pArea->currentIdx;
}

static bool hasEnoughCapacity(const NNSG2dOAMManageArea *pArea, uint16_t num) {
    return getCapacity(pArea) >= num;
}

static GXOamAffine *getAffineBufferPtr(uint16_t index) {
    GXOamAffine *pAff = (GXOamAffine *) attributeOamBuffer;
    return pAff + index;
}

static void loadOneAffine(const GXOamAffine *pAff, uint32_t offset) {
    offset += sizeof(uint16_t) * 3;
    GX_LoadOAM(&pAff->PA, offset + sizeof(GXOamAttr) * 0, sizeof(uint16_t));
    GX_LoadOAM(&pAff->PB, offset + sizeof(GXOamAttr) * 1, sizeof(uint16_t));
    GX_LoadOAM(&pAff->PC, offset + sizeof(GXOamAttr) * 2, sizeof(uint16_t));
    GX_LoadOAM(&pAff->PD, offset + sizeof(GXOamAttr) * 3, sizeof(uint16_t));
}

static void setAffineParams(const Mtx22 *mtx, uint16_t idx) {
    GXOamAffine *pAff = getAffineBufferPtr(idx);
    OAM_SetOBJAffine(pAff, mtx);
}

static void loadOam(uint16_t fromIdx, uint16_t toIdx) {
    GXOamAttr *pFrom = attributeOamBuffer;
    const uint16_t numArea = (uint16_t) (toIdx - fromIdx + 1);
    uint16_t offset = (uint16_t) (sizeof(GXOamAttr) * fromIdx);
    for (uint16_t i = 0; i < numArea; i++) {
        GX_LoadOAM(pFrom, offset, sizeof(GXOamAttr));

        offset += sizeof(GXOamAttr);
        pFrom++;
    }
}

static void loadAffine(uint16_t fromIdx, uint16_t toIdx) {
    GXOamAffine *pFrom = getAffineBufferPtr(fromIdx);
    const uint16_t numArea = (uint16_t) (toIdx - fromIdx + 1);
    uint16_t offset = (uint16_t) (sizeof(GXOamAffine) * fromIdx);
    for (uint16_t i = 0; i < numArea; i++) {
        loadOneAffine(pFrom, offset);

        offset += sizeof(GXOamAffine);
        pFrom++;
    }
}

static void NNS_G2dApplyOamManagerToHW() {
    loadOam(managedAttrArea.fromIdx, managedAttrArea.toIdx);
    loadAffine(managedAffineArea.fromIdx, managedAffineArea.toIdx);
}

void NNS_G2dResetOamManagerBuffer() {
    for (int i = 0; i < NELEMS(attributeOamBuffer); i++) {
        attributeOamBuffer[i].attr0 = GX_OAM_EFFECT_NODISPLAY;
    }

    managedAttrArea.currentIdx = managedAttrArea.fromIdx;
    managedAffineArea.currentIdx = managedAffineArea.fromIdx;
}

uint16_t NNS_G2dGetOamManagerOamCapacity() {
    return getCapacity(&managedAttrArea);
}

uint16_t NNS_G2dEntryOamManagerAffine(const Mtx22 *mtx) {
    if (hasEnoughCapacity(&managedAffineArea, 1)) {
        const uint16_t currentAffineIdx = managedAffineArea.currentIdx;

        setAffineParams(mtx, currentAffineIdx);

        managedAffineArea.currentIdx++;

        return currentAffineIdx;
    }
    RUNTIME_ASSERT(false);
    return 0;
}

bool NNS_G2dEntryOamManagerOam(const GXOamAttr *pOam, uint16_t num) {
    if (hasEnoughCapacity(&managedAttrArea, num)) {
        int i = 0;
        GXOamAttr *pOamAttr = &attributeOamBuffer[managedAttrArea.currentIdx];
        for (i = 0; i < num; i++) {
            pOamAttr[i].attr0 = pOam->attr0;
            pOamAttr[i].attr1 = pOam->attr1;
            pOamAttr[i].attr2 = pOam->attr2;

            managedAttrArea.currentIdx++;
            pOam++;
        }

        return true;
    }
    RUNTIME_ASSERT(false);
    return false;
}

void NNS_G2dApplyAndResetOamManagerBuffer() {
    NNS_G2dApplyOamManagerToHW();
    NNS_G2dResetOamManagerBuffer();
}
