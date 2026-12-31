#include <stdio.h>
#include <string.h>
#include <nitro/g2d/g2d_OAM.h>

#include "rocket/rocket_state.h"
#include "nitro/gx/gx_load.h"

#define NUM_HW_OAM_ATTR         128
#define NUM_HW_OAM_AFFINE       32
#define NUM_OAM_TYPES           3
#define OAM_SETTING_INVISIBLE   192
#define OAM_NOT_USED            0xFFFF

typedef struct OamAttributeCache {
    uint16_t reservationTable[NUM_HW_OAM_ATTR];
    GXOamAttr oamBuffer[NUM_HW_OAM_ATTR];
} OamAttributeCache;

typedef struct OamAffineCache {
    uint16_t reservationTable[NUM_HW_OAM_AFFINE];
} OamAffineCache;


typedef struct OamCache {
    OamAttributeCache attributeCache;
    OamAffineCache affineCache;
} OamCache;

static OamCache oamCache_[NUM_OAM_TYPES];
static uint16_t numRegisterdInstance_ = 0;


static bool IsManageAreaValid_(const NNSG2dOAMManageArea *pArea) {
    return pArea->currentIdx <= pArea->toIdx + 1 && pArea->fromIdx <= pArea->toIdx;
}


static uint16_t GetCapacity_(const NNSG2dOAMManageArea *pArea) {
    if (IsManageAreaValid_(pArea)) {
        return (uint16_t) ((int) pArea->toIdx - pArea->currentIdx + 1);
    }
    return 0;
}


static OamCache *GetOamCachePtr_(NNSG2dOamType type) {
    return &oamCache_[type];
}

static GXOamAttr *GetOamBufferPtr_(NNSG2dOamType type, uint16_t index) {
    OamCache *pOamCache = GetOamCachePtr_(type);
    return pOamCache->attributeCache.oamBuffer + index;
}


static uint32_t GetSizeOfManageArea_(const NNSG2dOAMManageArea *pArea) {
    if (IsManageAreaValid_(pArea)) {
        return sizeof(GXOamAttr) * (uint16_t) (pArea->toIdx - pArea->fromIdx + 1);
    }
    return 0;
}

static GXOamAttr *GetOamFromPtr_(NNSG2dOamManagerInstance *pMan) {
    GXOamAttr *pFrom = GetOamBufferPtr_(pMan->type, pMan->managedAttrArea.fromIdx);
    return pFrom;
}

static void ResetOam_(NNSG2dOamType type, uint16_t fromIdx, uint16_t toIdx) {
    GXOamAttr *pFrom = GetOamBufferPtr_(type, fromIdx);
    const uint16_t numArea = (uint16_t) (toIdx - fromIdx + 1);

    for (uint16_t i = 0; i < numArea; i++) {
        *((uint16_t *) pFrom) = OAM_SETTING_INVISIBLE;
        pFrom++;
    }
}

void NNS_G2dResetOamManagerBuffer(NNSG2dOamManagerInstance *pMan) {
    if (pMan->bFastTransferEnable) {
        const uint32_t szByte = GetSizeOfManageArea_(&pMan->managedAttrArea);
        void *pData = GetOamFromPtr_(pMan);

        //DC_InvalidateRange(pData, szByte);
        uint32_t *words = pData;
        for (uint32_t i = 0; i < szByte / sizeof(*words); i++) {
            words[i] = OAM_SETTING_INVISIBLE;
        }
    } else {
        ResetOam_(pMan->type, pMan->managedAttrArea.fromIdx, pMan->managedAttrArea.toIdx);
    }

    pMan->managedAttrArea.currentIdx = pMan->managedAttrArea.fromIdx;
    pMan->managedAffineArea.currentIdx = pMan->managedAffineArea.fromIdx;
}


static bool IsOamNotUsed_(uint16_t *pResvTblHead, uint16_t from, uint16_t to) {
    const uint16_t *pCursor = pResvTblHead + from;
    const uint16_t *pEnd = pResvTblHead + to;

    while (pCursor <= pEnd) {
        if (*pCursor != OAM_NOT_USED) {
            return false;
        }
        pCursor++;
    }
    return true;
}

static uint16_t *GetOamReservationTblPtr_(NNSG2dOamType type) {
    OamCache *pOamCache = GetOamCachePtr_(type);
    return pOamCache->attributeCache.reservationTable;
}

static uint16_t GetNewGUID_(void) {
    return numRegisterdInstance_++;
}


static uint16_t *GetAffineReservationTblPtr_(NNSG2dOamType type) {
    OamCache *pOamCache = GetOamCachePtr_(type);
    return pOamCache->affineCache.reservationTable;
}

static void DoReserveArea_(uint16_t *pResvTblHead, uint16_t from, uint16_t to, uint16_t ownerGUID) {
    for (uint32_t i = from; i <= to; i++) {
        pResvTblHead[i] = ownerGUID;
    }
}


bool NNS_G2dGetNewOamManagerInstance(NNSG2dOamManagerInstance *pMan, uint16_t fromOBJ, uint16_t numOBJ, uint16_t fromAffine, uint16_t numAffine, NNSG2dOamType type) {
    uint16_t *pReserveTbl = GetOamReservationTblPtr_(type);
    const uint16_t toOBJ = (uint16_t) (fromOBJ + (numOBJ - 1));


    if (IsOamNotUsed_(pReserveTbl, fromOBJ, toOBJ)) {
        pMan->GUID = GetNewGUID_();
        pMan->managedAttrArea.fromIdx = fromOBJ;
        pMan->managedAttrArea.toIdx = toOBJ;
        pMan->managedAttrArea.currentIdx = fromOBJ;

        DoReserveArea_(pReserveTbl, fromOBJ, toOBJ, pMan->GUID);
    } else {
        printf("Failure in NNS_G2dGetNewManagerInstance().\n The manageArea that you specified has been used by someone.");
        return false;
    }

    pReserveTbl = GetAffineReservationTblPtr_(type);

    if (numAffine == 0) {
        pMan->managedAffineArea.fromIdx = NUM_HW_OAM_AFFINE;
        pMan->managedAffineArea.toIdx = 0;
        pMan->managedAffineArea.currentIdx = pMan->managedAffineArea.fromIdx;
    } else {
        const uint16_t toAffine = (uint16_t) (fromAffine + (numAffine - 1));

        if (IsOamNotUsed_(pReserveTbl, fromAffine, toAffine)) {
            pMan->managedAffineArea.fromIdx = fromAffine;
            pMan->managedAffineArea.toIdx = toAffine;
            pMan->managedAffineArea.currentIdx = fromAffine;

            DoReserveArea_(pReserveTbl, fromAffine, toAffine, pMan->GUID);
        } else {
            printf("Failure in NNS_G2dGetNewManagerInstanceNew().\n The manageArea that you specified has been used by someone.");
            return false;
        }
    }

    pMan->bFastTransferEnable = false;
    pMan->type = type;

    return true;
}

static bool HasEnoughCapacity_(const NNSG2dOAMManageArea *pArea, uint16_t num) {
    return GetCapacity_(pArea) >= num;
}

static GXOamAffine *GetAffineBufferPtr_(NNSG2dOamType type, uint16_t index) {
    GXOamAffine *pAff = (GXOamAffine *) GetOamBufferPtr_(type, 0);
    return pAff + index;
}

void SetAffineParams_(NNSG2dOamType type, const Mtx22 *mtx, uint16_t idx) {
    GXOamAffine *pAff = GetAffineBufferPtr_(type, idx);
    G2_SetOBJAffine(pAff, mtx);
}


uint16_t NNS_G2dGetOamManagerOamCapacity(NNSG2dOamManagerInstance *pMan) {
    return GetCapacity_(&pMan->managedAttrArea);
}

uint16_t NNS_G2dEntryOamManagerAffine(NNSG2dOamManagerInstance *pMan, const Mtx22 *mtx) {
    if (HasEnoughCapacity_(&pMan->managedAffineArea, 1)) {
        const uint16_t currentAffineIdx = pMan->managedAffineArea.currentIdx;

        SetAffineParams_(pMan->type, mtx, currentAffineIdx);

        pMan->managedAffineArea.currentIdx++;

        return currentAffineIdx;
    }
    printf("The OamBuffer has no capacity enough to store new Affine Paramater.");
    return 0;
}

static GXOamAttr *GetOamCurrentPtr_(NNSG2dOamManagerInstance *pMan) {
    GXOamAttr *pret = GetOamBufferPtr_(pMan->type, pMan->managedAttrArea.currentIdx);
    return pret;
}


bool NNS_G2dEntryOamManagerOam(NNSG2dOamManagerInstance *pMan, const GXOamAttr *pOam, uint16_t num) {
    if (HasEnoughCapacity_(&pMan->managedAttrArea, num)) {
        int i = 0;
        GXOamAttr *pOamAttr = GetOamCurrentPtr_(pMan);
        for (i = 0; i < num; i++) {
            pOamAttr[i].attr0 = pOam->attr0;
            pOamAttr[i].attr1 = pOam->attr1;
            pOamAttr[i].attr2 = pOam->attr2;

            pMan->managedAttrArea.currentIdx++;
            pOam++;
        }

        return true;
    }
    printf("The OamBuffer has no capacity enough to store new Oam.");
    return false;
}

typedef void (OBJLoadFunction)(const void *pSrc, uint32_t offset, uint32_t szByte);


static void CpuLoadOAMSub_(const void *pSrc, uint32_t offset, uint32_t szByte) {
    if (offset + szByte <= sizeof(rocketGraphicsState.oam)) {
        memcpy(rocketGraphicsState.oam + offset, pSrc, szByte);
    }
}

static void LoadOneAffine_(const GXOamAffine *pAff, uint32_t offset) {
    offset += sizeof(uint16_t) * 3;
    CpuLoadOAMSub_(&pAff->PA, offset + sizeof(GXOamAttr) * 0, sizeof(uint16_t));
    CpuLoadOAMSub_(&pAff->PB, offset + sizeof(GXOamAttr) * 1, sizeof(uint16_t));
    CpuLoadOAMSub_(&pAff->PC, offset + sizeof(GXOamAttr) * 2, sizeof(uint16_t));
    CpuLoadOAMSub_(&pAff->PD, offset + sizeof(GXOamAttr) * 3, sizeof(uint16_t));
}


static void LoadOamAndAffineFast_(NNSG2dOamType type, uint16_t fromIdx, uint16_t toIdx) {
    GXOamAttr *pFrom = GetOamBufferPtr_(type, fromIdx);
    const uint16_t szByte = (uint16_t) (sizeof(GXOamAttr) * (toIdx - fromIdx + 1));
    uint16_t offset = (uint16_t) (sizeof(GXOamAttr) * fromIdx);

    switch (type) {
        case NNS_G2D_OAMTYPE_SUB:
            GXS_LoadOAM(pFrom, offset, szByte);
            break;
        default: RUNTIME_ASSERT(false);
            break;
    }
}

static void LoadOam_(NNSG2dOamType type, uint16_t fromIdx, uint16_t toIdx) {
    GXOamAttr *pFrom = GetOamBufferPtr_(type, fromIdx);
    const uint16_t numArea = (uint16_t) (toIdx - fromIdx + 1);
    uint16_t offset = (uint16_t) (sizeof(GXOamAttr) * fromIdx);
    for (uint16_t i = 0; i < numArea; i++) {
        CpuLoadOAMSub_(pFrom, offset, sizeof(GXOamAttr));

        offset += sizeof(GXOamAttr);
        pFrom++;
    }
}

static void LoadAffine_(NNSG2dOamType type, uint16_t fromIdx, uint16_t toIdx) {
    GXOamAffine *pFrom = GetAffineBufferPtr_(type, fromIdx);
    const uint16_t numArea = (uint16_t) (toIdx - fromIdx + 1);
    uint16_t offset = (uint16_t) (sizeof(GXOamAffine) * fromIdx);
    uint16_t i;
    for (i = 0; i < numArea; i++) {
        LoadOneAffine_(pFrom, offset);

        offset += sizeof(GXOamAffine);
        pFrom++;
    }
}

static void NNS_G2dApplyOamManagerToHW(NNSG2dOamManagerInstance *pMan) {
    if (pMan->bFastTransferEnable) {
        LoadOamAndAffineFast_(pMan->type, pMan->managedAttrArea.fromIdx, pMan->managedAttrArea.toIdx);
    } else {
        LoadOam_(pMan->type, pMan->managedAttrArea.fromIdx, pMan->managedAttrArea.toIdx);

        if (IsManageAreaValid_(&pMan->managedAffineArea)) {
            LoadAffine_(pMan->type, pMan->managedAffineArea.fromIdx, pMan->managedAffineArea.toIdx);
        }
    }
}

void NNS_G2dApplyAndResetOamManagerBuffer(NNSG2dOamManagerInstance *pMan) {
    NNS_G2dApplyOamManagerToHW(pMan);
    NNS_G2dResetOamManagerBuffer(pMan);
}

static void DoRestoreArea_(uint16_t *pResvTblHead, uint16_t from, uint16_t to) {
    for (uint32_t i = from; i <= to; i++) {
        pResvTblHead[i] = OAM_NOT_USED;
    }
}


static void SetOamReservationTblNotUsed_(NNSG2dOamType type) {
    DoRestoreArea_(GetOamReservationTblPtr_(type), 0, NUM_HW_OAM_ATTR - 1);
}

static void ClearOamByDefaultValue_(NNSG2dOamType type) {
    uint16_t *words = (uint16_t *) GetOamBufferPtr_(type, 0);
    for (size_t i = 0; i < sizeof(GXOamAttr) * NUM_HW_OAM_ATTR / sizeof(*words); i++) {
        words[i] = OAM_SETTING_INVISIBLE;
    }
}

static void SetAffineReservationTblNotUsed_(NNSG2dOamType type) {
    DoRestoreArea_(GetAffineReservationTblPtr_(type), 0, NUM_HW_OAM_AFFINE - 1);
}

void NNS_G2dInitOamManagerModule() {
    ClearOamByDefaultValue_(NNS_G2D_OAMTYPE_MAIN);
    ClearOamByDefaultValue_(NNS_G2D_OAMTYPE_SUB);
    ClearOamByDefaultValue_(NNS_G2D_OAMTYPE_SOFTWAREEMULATION);

    SetOamReservationTblNotUsed_(NNS_G2D_OAMTYPE_MAIN);
    SetOamReservationTblNotUsed_(NNS_G2D_OAMTYPE_SUB);
    SetOamReservationTblNotUsed_(NNS_G2D_OAMTYPE_SOFTWAREEMULATION);

    SetAffineReservationTblNotUsed_(NNS_G2D_OAMTYPE_MAIN);
    SetAffineReservationTblNotUsed_(NNS_G2D_OAMTYPE_SUB);
    SetAffineReservationTblNotUsed_(NNS_G2D_OAMTYPE_SOFTWAREEMULATION);
}
