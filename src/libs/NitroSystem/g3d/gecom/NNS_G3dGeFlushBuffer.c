/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 NNS_G3dGeBuffer[];
s32 NNS_G3dGeWaitSendDL();
s32 MIi_CpuSend32();

void NNS_G3dGeFlushBuffer(void) {
    s32 t0 = *(u32 *)((u8 *)NNS_G3dGeBuffer + 0x4);
    if (t0 != 0) {
        NNS_G3dGeWaitSendDL(t0);
    }
    s32 t1 = *(u32 *)NNS_G3dGeBuffer;
    if (t1 != 0) {
        s32 t2 = *(u32 *)t1;
        if (t2 != 0) {
            MIi_CpuSend32((t1 + 0x4), 0x4000400, (t2 << 2));
            *(u32 *)*(u32 *)NNS_G3dGeBuffer = 0;
        }
    }
}

#pragma thumb reset
