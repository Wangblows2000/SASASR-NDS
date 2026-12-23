/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 OS_DisableInterrupts();
s32 OS_RestoreInterrupts();

void FS_CancelFile(u8 *p0) {
    s32 t0 = OS_DisableInterrupts();
    s32 v1 = 1;
    if ((*(u32 *)((u8 *)p0 + 0xc) & 1) == 0) {
        v1 = 0;
    }
    if (v1 != 0) {
        *(u32 *)((u8 *)p0 + 0xc) = (2 | *(u32 *)((u8 *)p0 + 0xc));
        *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x8) + 0x14) = (0x20 | *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x8) + 0x14));
    }
    OS_RestoreInterrupts(t0);
}

#pragma thumb reset
