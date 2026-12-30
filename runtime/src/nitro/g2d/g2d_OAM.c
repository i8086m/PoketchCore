#include <stdio.h>
#include <string.h>
#include <nitro/g2d/g2d_OAM.h>

#include "core/rocket/rocket_state.h"
#include "memory.h"

#define NUM_HW_OAM_ATTR         128
#define NUM_HW_OAM_AFFINE       32
#define NUM_OAM_TYPES           3
#define OAM_SETTING_INVISIBLE   192
#define OAM_NOT_USED            0xFFFF

typedef struct OamAttributeCache {
    u16 reservationTable[NUM_HW_OAM_ATTR];
    GXOamAttr oamBuffer[NUM_HW_OAM_ATTR];
} OamAttributeCache;

typedef struct OamAffineCache {
    u16 reservationTable[NUM_HW_OAM_AFFINE];
} OamAffineCache;


typedef struct OamCache {
    OamAttributeCache attributeCache;
    OamAffineCache affineCache;
} OamCache;

static OamCache oamCache_[NUM_OAM_TYPES];
static u16 numRegisterdInstance_ = 0;


static BOOL IsManageAreaValid_(const NNSG2dOAMManageArea *pArea) {
    return pArea->currentIdx <= pArea->toIdx + 1 && pArea->fromIdx <= pArea->toIdx;
}


static u16 GetCapacity_(const NNSG2dOAMManageArea *pArea) {
    if (IsManageAreaValid_(pArea)) {
        return (u16) ((int) pArea->toIdx - pArea->currentIdx + 1);
    }
    return 0;
}


static OamCache *GetOamCachePtr_(NNSG2dOamType type) {
    return &oamCache_[type];
}

static GXOamAttr *GetOamBufferPtr_(NNSG2dOamType type, u16 index) {
    OamCache *pOamCache = GetOamCachePtr_(type);
    return pOamCache->attributeCache.oamBuffer + index;
}


static u32 GetSizeOfManageArea_(const NNSG2dOAMManageArea *pArea) {
    if (IsManageAreaValid_(pArea)) {
        return sizeof(GXOamAttr) * (u16) (pArea->toIdx - pArea->fromIdx + 1);
    }
    return 0;
}

static GXOamAttr *GetOamFromPtr_(NNSG2dOamManagerInstance *pMan) {
    GXOamAttr *pFrom = GetOamBufferPtr_(pMan->type, pMan->managedAttrArea.fromIdx);
    return pFrom;
}

static void ResetOam_(NNSG2dOamType type, u16 fromIdx, u16 toIdx) {
    GXOamAttr *pFrom = GetOamBufferPtr_(type, fromIdx);
    const u16 numArea = (u16) (toIdx - fromIdx + 1);

    for (u16 i = 0; i < numArea; i++) {
        *((u16 *) pFrom) = OAM_SETTING_INVISIBLE;
        pFrom++;
    }
}

void NNS_G2dResetOamManagerBuffer(NNSG2dOamManagerInstance *pMan) {
    if (pMan->bFastTransferEnable) {
        const u32 szByte = GetSizeOfManageArea_(&pMan->managedAttrArea);
        void *pData = GetOamFromPtr_(pMan);

        //DC_InvalidateRange(pData, szByte);
        MI_CpuFill32(pData, OAM_SETTING_INVISIBLE, szByte);
    } else {
        ResetOam_(pMan->type, pMan->managedAttrArea.fromIdx, pMan->managedAttrArea.toIdx);
    }

    pMan->managedAttrArea.currentIdx = pMan->managedAttrArea.fromIdx;
    pMan->managedAffineArea.currentIdx = pMan->managedAffineArea.fromIdx;
}


static BOOL IsOamNotUsed_(u16 *pResvTblHead, u16 from, u16 to) {
    const u16 *pCursor = pResvTblHead + from;
    const u16 *pEnd = pResvTblHead + to;

    while (pCursor <= pEnd) {
        if (*pCursor != OAM_NOT_USED) {
            return FALSE;
        }
        pCursor++;
    }
    return TRUE;
}

static u16 *GetOamReservationTblPtr_(NNSG2dOamType type) {
    OamCache *pOamCache = GetOamCachePtr_(type);
    return pOamCache->attributeCache.reservationTable;
}

static u16 GetNewGUID_(void) {
    return numRegisterdInstance_++;
}


static u16 *GetAffineReservationTblPtr_(NNSG2dOamType type) {
    OamCache *pOamCache = GetOamCachePtr_(type);
    return pOamCache->affineCache.reservationTable;
}

static void DoReserveArea_(u16 *pResvTblHead, u16 from, u16 to, u16 ownerGUID) {
    MI_CpuFill16(pResvTblHead + from, ownerGUID, sizeof(u16) * (u32) (to - from + 1));
}


BOOL NNS_G2dGetNewOamManagerInstance(NNSG2dOamManagerInstance *pMan, u16 fromOBJ, u16 numOBJ, u16 fromAffine, u16 numAffine, NNSG2dOamType type) {
    u16 *pReserveTbl = GetOamReservationTblPtr_(type);
    const u16 toOBJ = (u16) (fromOBJ + (numOBJ - 1));


    if (IsOamNotUsed_(pReserveTbl, fromOBJ, toOBJ)) {
        pMan->GUID = GetNewGUID_();
        pMan->managedAttrArea.fromIdx = fromOBJ;
        pMan->managedAttrArea.toIdx = toOBJ;
        pMan->managedAttrArea.currentIdx = fromOBJ;

        DoReserveArea_(pReserveTbl, fromOBJ, toOBJ, pMan->GUID);
    } else {
        printf("Failure in NNS_G2dGetNewManagerInstance().\n The manageArea that you specified has been used by someone.");
        return FALSE;
    }

    pReserveTbl = GetAffineReservationTblPtr_(type);

    if (numAffine == 0) {
        pMan->managedAffineArea.fromIdx = NUM_HW_OAM_AFFINE;
        pMan->managedAffineArea.toIdx = 0;
        pMan->managedAffineArea.currentIdx = pMan->managedAffineArea.fromIdx;
    } else {
        const u16 toAffine = (u16) (fromAffine + (numAffine - 1));

        if (IsOamNotUsed_(pReserveTbl, fromAffine, toAffine)) {
            pMan->managedAffineArea.fromIdx = fromAffine;
            pMan->managedAffineArea.toIdx = toAffine;
            pMan->managedAffineArea.currentIdx = fromAffine;

            DoReserveArea_(pReserveTbl, fromAffine, toAffine, pMan->GUID);
        } else {
            printf("Failure in NNS_G2dGetNewManagerInstanceNew().\n The manageArea that you specified has been used by someone.");
            return FALSE;
        }
    }

    pMan->bFastTransferEnable = FALSE;
    pMan->type = type;

    return TRUE;
}

static BOOL HasEnoughCapacity_(const NNSG2dOAMManageArea *pArea, u16 num) {
    return GetCapacity_(pArea) >= num;
}

static GXOamAffine *GetAffineBufferPtr_(NNSG2dOamType type, u16 index) {
    GXOamAffine *pAff = (GXOamAffine *) GetOamBufferPtr_(type, 0);
    return pAff + index;
}

void SetAffineParams_(NNSG2dOamType type, const MtxFx22 *mtx, u16 idx) {
    GXOamAffine *pAff = GetAffineBufferPtr_(type, idx);
    G2_SetOBJAffine(pAff, mtx);
}


u16 NNS_G2dGetOamManagerOamCapacity(NNSG2dOamManagerInstance *pMan) {
    return GetCapacity_(&pMan->managedAttrArea);
}

u16 NNS_G2dEntryOamManagerAffine(NNSG2dOamManagerInstance *pMan, const MtxFx22 *mtx) {
    if (HasEnoughCapacity_(&pMan->managedAffineArea, 1)) {
        const u16 currentAffineIdx = pMan->managedAffineArea.currentIdx;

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


BOOL NNS_G2dEntryOamManagerOam(NNSG2dOamManagerInstance *pMan, const GXOamAttr *pOam, u16 num) {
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

        return TRUE;
    }
    printf("The OamBuffer has no capacity enough to store new Oam.");
    return FALSE;
}

typedef void (OBJLoadFunction)(const void *pSrc, u32 offset, u32 szByte);


static void CpuLoadOAMSub_(const void *pSrc, u32 offset, u32 szByte) {
    if (offset + szByte <= sizeof(rocketGraphicsState.oam)) {
        memcpy(rocketGraphicsState.oam + offset, pSrc, szByte);
    }
}

static void LoadOneAffine_(const GXOamAffine *pAff, u32 offset) {
    offset += sizeof(u16) * 3;
    CpuLoadOAMSub_(&pAff->PA, offset + sizeof(GXOamAttr) * 0, sizeof(u16));
    CpuLoadOAMSub_(&pAff->PB, offset + sizeof(GXOamAttr) * 1, sizeof(u16));
    CpuLoadOAMSub_(&pAff->PC, offset + sizeof(GXOamAttr) * 2, sizeof(u16));
    CpuLoadOAMSub_(&pAff->PD, offset + sizeof(GXOamAttr) * 3, sizeof(u16));
}


static void LoadOamAndAffineFast_(NNSG2dOamType type, u16 fromIdx, u16 toIdx) {
    GXOamAttr *pFrom = GetOamBufferPtr_(type, fromIdx);
    const u16 szByte = (u16) (sizeof(GXOamAttr) * (toIdx - fromIdx + 1));
    u16 offset = (u16) (sizeof(GXOamAttr) * fromIdx);

    DC_FlushRange(pFrom, szByte);

    switch (type) {
        case NNS_G2D_OAMTYPE_SUB:
            GXS_LoadOAM(pFrom, offset, szByte);
            break;
        default: RUNTIME_ASSERT(FALSE);
            break;
    }
}

static void LoadOam_(NNSG2dOamType type, u16 fromIdx, u16 toIdx) {
    GXOamAttr *pFrom = GetOamBufferPtr_(type, fromIdx);
    const u16 numArea = (u16) (toIdx - fromIdx + 1);
    u16 offset = (u16) (sizeof(GXOamAttr) * fromIdx);
    for (u16 i = 0; i < numArea; i++) {
        CpuLoadOAMSub_(pFrom, offset, sizeof(GXOamAttr));

        offset += sizeof(GXOamAttr);
        pFrom++;
    }
}

static void LoadAffine_(NNSG2dOamType type, u16 fromIdx, u16 toIdx) {
    GXOamAffine *pFrom = GetAffineBufferPtr_(type, fromIdx);
    const u16 numArea = (u16) (toIdx - fromIdx + 1);
    u16 offset = (u16) (sizeof(GXOamAffine) * fromIdx);
    u16 i;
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

static void DoRestoreArea_(u16 *pResvTblHead, u16 from, u16 to) {
    MI_CpuFill16(pResvTblHead + from, OAM_NOT_USED, sizeof(u16) * (u32) (to - from + 1));
}


static void SetOamReservationTblNotUsed_(NNSG2dOamType type) {
    DoRestoreArea_(GetOamReservationTblPtr_(type), 0, NUM_HW_OAM_ATTR - 1);
}

static void ClearOamByDefaultValue_(NNSG2dOamType type) {
    MI_CpuFill16(GetOamBufferPtr_(type, 0), OAM_SETTING_INVISIBLE, sizeof(GXOamAttr) * NUM_HW_OAM_ATTR);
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
