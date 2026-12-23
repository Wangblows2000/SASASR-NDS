#include <nitro/types.h>
#include "libs/NitroSDK/gx/gx_g3imm.h"
#include "libs/NitroSDK/gx/gx_asm.h"

#pragma thumb on

void G3_LoadMtx44(s32 p0) {
    *(volatile u32 *)0x4000400 = 0x16;
    ((s32 (*)())GX_SendFifo64B)(p0, 0x4000400, 0x16);
}

void G3_LoadMtx43(s32 p0) {
    *(volatile u32 *)0x4000400 = 0x17;
    ((s32 (*)())GX_SendFifo48B)(p0, 0x4000400, 0x17);
}

void G3_Shininess(s32 p0) {
    *(volatile u32 *)0x4000400 = 0x34;
    ((s32 (*)())GX_SendFifo128B)(p0, 0x4000400, 0x34);
}

#pragma thumb reset

