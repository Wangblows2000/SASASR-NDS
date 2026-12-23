/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_Terminate();
s32 CARDi_BeginBackupCommand();
s32 CARDi_IdentifyBackupCore();
void CARDi_IdentifyBackupTask();
s32 CARDi_ExecuteTask();

void CARD_IdentifyBackup(s32 p0) {
    if ((s32)p0 == 0) {
        OS_Terminate();
    }
    CARDi_BeginBackupCommand(0, 0, 0);
    CARDi_IdentifyBackupCore(p0);
    CARDi_ExecuteTask((u32)CARDi_IdentifyBackupTask, 0);
}

#pragma thumb reset
