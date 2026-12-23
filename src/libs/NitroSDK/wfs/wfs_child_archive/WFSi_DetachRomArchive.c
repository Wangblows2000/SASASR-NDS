/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02113d10[];
s32 FS_FindArchive();
s32 FS_SuspendArchive();
void WFSi_EndedArchiveProc();
s32 FS_SetArchiveProc();
s32 FS_ResumeArchive();

void WFSi_DetachRomArchive(void) {
    s32 t0 = FS_FindArchive(data_02113d10, 3);
    FS_SuspendArchive();
    FS_SetArchiveProc(t0, (u32)WFSi_EndedArchiveProc, -1);
    FS_ResumeArchive(t0);
}

#pragma thumb reset
