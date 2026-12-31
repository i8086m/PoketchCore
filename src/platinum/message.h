#pragma once


#include "platinum/narc.h"
#include "platinum/string_gf.h"


typedef struct MessageLoader {
    uint16_t narcID;
    uint16_t bankID;
} MessageLoader;



/**
 * @brief Load a message bank from an archive, then load an entry from that bank
 * and copy it into a destination String struct.
 *
 * @param narcID    Archive from which to load the message bank.
 * @param bankID    Index of the bank to load from the archive.
 * @param entryID   Index of the entry to load from the bank.
 * @return A newly-allocated String struct containing the loaded bank entry.
 */
String *MessageBank_GetNewStringFromNARC(enum NarcID narcID, uint32_t bankID, uint32_t entryID);

/**
 * @brief Initialize a new MessageLoader struct targeting a given archive and
 * message bank.
 *
 * @param narcID    Archive from which to load any banks.
 * @param bankID    Index of the bank we are targeting.
 * @return Initialized MessageLoader struct.
 */
MessageLoader *MessageLoader_Init(enum NarcID narcID, uint32_t bankID);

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
void MessageLoader_GetString(const MessageLoader *loader, uint32_t entryID, String *string);
