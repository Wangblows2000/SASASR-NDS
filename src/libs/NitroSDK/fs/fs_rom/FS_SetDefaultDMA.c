/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
extern u8 fsi_default_dma_no[];
extern u8 fsi_arc_rom[];
s32 FS_SuspendArchive();
s32 FS_ResumeArchive();
s32 OS_RestoreInterrupts();

s32 FS_SetDefaultDMA(s32 p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = *(u32 *)fsi_default_dma_no;
    s32 t2 = FS_SuspendArchive(fsi_arc_rom);
    *(u32 *)fsi_default_dma_no = p0;
    if (t2 != 0) {
        FS_ResumeArchive(fsi_arc_rom);
    }
    OS_RestoreInterrupts(t0);
    return t1;
}

#pragma thumb reset
