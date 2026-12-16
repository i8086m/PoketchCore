#pragma once

#include "field/field_system_decl.h"

#include "field_task.h"


typedef struct RadarChain {
    u32 dummy;
} RadarChain;


void GetRadarMon(RadarChain *chain, int *species, int *level);

int GetChainCount(FieldSystem *fieldSystem);
