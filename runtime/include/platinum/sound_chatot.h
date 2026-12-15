#pragma once

#include "constants/sound.h"

#include "struct_defs/chatot_cry.h"

BOOL Sound_UpdateChatotCry();

BOOL Sound_IsRecordedChatotCryPlayable(const ChatotCry *cry);

BOOL Sound_Impl_PlayChatotCry(const ChatotCry *cry, u32 unused, int volume, int pan);

void Sound_StopChatotCry();

MICResult Sound_StartRecordingChatotCry();

MICResult Sound_StopRecordingChatotCry();

void Sound_StoreRecordedChatotCry(ChatotCry *cry);

void Sound_SetUsingDefaultChatotCry(u8 value);

BOOL Sound_PlayChatotCry(ChatotCry *cry, u32 unused, int volume, int pan);

BOOL Sound_PlayDelayedChatotCry(ChatotCry *cry, u32 unused, int volume, int pan, u8 delay);

int Sound_GetChatterActivationParameter(ChatotCry *cry);

BOOL Sound_CanPlayChatotCry(enum PokemonCryMod cryMod);
