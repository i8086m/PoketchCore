#include "comm_manager.h"



typedef void (*CommTaskFunc)(void);

/**
 * @brief Initializes the Communication Manager for the Link Search poketch app. Always initializes as a client.
 *
 * @param saveData
 */
void CommManager_InitializePoketchLinkSearch(SaveData *saveData)
{ }

/**
 * @brief Ends the connection used by the Poketch Link Search app
 */
void CommManager_EndPoketchLinkSearch(void)
{ }

/**
 * @brief Checks if the communication manager is in a poketch search state
 *
 * @return TRUE if the current task is CommTask_ScanPoketch
 */
BOOL CommManager_IsPoketchSearching(void)
{
    return FALSE;
}