#include <nitro/types.h>
#include "libs/NitroSDK/gx/gx_state.h"
#include "libs/NitroSDK/gx/gx_vramcnt.h"

/* templates.py: lifted from the ROM instruction stream, verified by match.py. */

#pragma thumb on

void GX_InitGXState(void) {
    *(u16 *)gGXState = 0;
    *(u16 *)((u8 *)gGXState + 0x2) = 0;
    *(u16 *)((u8 *)gGXState + 0x4) = 0;
    *(u16 *)((u8 *)gGXState + 0x6) = 0;
    *(u16 *)((u8 *)gGXState + 0x8) = 0;
    *(u16 *)((u8 *)gGXState + 0xa) = 0;
    *(u16 *)((u8 *)gGXState + 0xc) = 0;
    *(u16 *)((u8 *)gGXState + 0xe) = 0;
    *(u16 *)((u8 *)gGXState + 0x10) = 0;
    *(u16 *)((u8 *)gGXState + 0x12) = 0;
    *(u16 *)((u8 *)gGXState + 0x14) = 0;
    *(u16 *)((u8 *)gGXState + 0x16) = 0;
    *(u16 *)((u8 *)gGXState + 0x18) = 0;
    *(volatile u32 *)0x4000240 = 0;
    *(volatile u8 *)0x4000244 = 0;
    *(volatile u8 *)0x4000245 = 0;
    *(volatile u8 *)0x4000246 = 0;
    *(volatile u16 *)0x4000248 = 0;
}

#pragma thumb reset
