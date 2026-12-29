#pragma once

#include "generated/text_banks.h"

#include "narc.h"
#include "string_gf.h"


typedef struct MessageLoader {
    u16 heapID;
    u16 narcID;
    u16 bankID;
} MessageLoader;

enum MessageLoaderMode {
    MSG_LOADER_LOAD_ON_DEMAND,
};

/**
 * @brief Load a message bank from an archive, then load an entry from that bank
 * and copy it into a destination String struct.
 *
 * @param narcID    Archive from which to load the message bank.
 * @param bankID    Index of the bank to load from the archive.
 * @param entryID   Index of the entry to load from the bank.
 * @param heapID    Heap on which to allocate the loaded archive.
 * @return A newly-allocated String struct containing the loaded bank entry.
 */
String *MessageBank_GetNewStringFromNARC(enum NarcID narcID, u32 bankID, u32 entryID, u32 heapID);

/**
 * @brief Initialize a new MessageLoader struct targeting a given archive and
 * message bank.
 *
 * @param mode      The load-mode; controls whether to load the entire bank at init or retrieve each message as needed.
 * @param narcID    Archive from which to load any banks.
 * @param bankID    Index of the bank we are targeting.
 * @param heapID    Heap on which to allocate the loaded archive.
 * @return Initialized MessageLoader struct.
 */
MessageLoader *MessageLoader_Init(enum MessageLoaderMode mode, enum NarcID narcID, u32 bankID, u32 heapID);

/**
 * @brief Free a MessageLoader struct back to its owning heap.
 *
 * @param loader    The struct to be freed.
 */
void MessageLoader_Free(MessageLoader *loader);

/**
 * @brief Load a bank entry into the destination String struct.
 *
 * @param loader    The loader; controls the entry load from a message bank.
 * @param entryID   The entry to be loaded from the loader's target bank.
 * @param string    Destination String struct.
 */
void MessageLoader_GetString(const MessageLoader *loader, u32 entryID, String *string);
