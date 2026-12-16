#pragma once



void GXLayers_DisableEngineALayers();

void GXLayers_EngineAToggleLayers(u8 layerMask, u8 enable);

void GXLayers_EngineASetLayers(int layers);

void GXLayers_DisableEngineBLayers();

void GXLayers_EngineBToggleLayers(u8 layerMask, u8 enable);

void GXLayers_EngineBSetLayers(int layers);

void GXLayers_TurnBothDispOn();

int GXLayers_EngineAGetLayers();
