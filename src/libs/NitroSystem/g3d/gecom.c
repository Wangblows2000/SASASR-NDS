#include <nitro/types.h>
#include "libs/NitroSystem/g3d/gecom.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct UnkStruct_02126368 UnkStruct_02126368;

struct UnkStruct_02126368 { s32 a; volatile s32 busy; };

#pragma thumb on

void NNS_G3dGeFlushBuffer(void) {
    s32 t0 = *(u32 *)((u8 *)NNS_G3dGeBuffer + 0x4);
    if (t0 != 0) {
        ((s32 (*)())NNS_G3dGeWaitSendDL)(t0);
    }
    s32 t1 = *(u32 *)NNS_G3dGeBuffer;
    if (t1 != 0) {
        s32 t2 = *(u32 *)t1;
        if (t2 != 0) {
            MIi_CpuSend32((const void *)(t1 + 0x4), (volatile void *)DSREG(0x4000400), (t2 << 2));
            *(u32 *)*(u32 *)NNS_G3dGeBuffer = 0;
        }
    }
}

void NNS_G3dGeWaitSendDL(void) {
    while ((*(UnkStruct_02126368 *)NNS_G3dGeBuffer).busy != 0) {}
}

void simpleUnlock_(u8 *p0) {
    *(u32 *)p0 = 0;
}

void NNS_G3dGeUseFastDma(s32 p0) {
    *(u32 *)((u8 *)NNS_G3dGeBuffer + 0x8) = p0;
}

#pragma thumb reset

