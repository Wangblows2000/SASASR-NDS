#include <nitro/types.h>
#include "libs/NitroSDK/gx/gx_g3.h"
#include "libs/NitroSDK/gx/gx_g3c.h"

#pragma thumb on

void G3_BeginMakeDL(u8 *p0, s32 p1, s32 p2) {
    *(u32 *)((u8 *)p0 + 0x8) = p1;
    *(u32 *)p0 = p1;
    *(u32 *)((u8 *)p0 + 0x4) = (u32)((u8 *)p1 + 0x4);
    *(u32 *)((u8 *)p0 + 0xc) = p2;
    *(u32 *)((u8 *)p0 + 0x10) = 0;
}

#pragma thumb reset

u32 G3_EndMakeDL(GXDLInfo *p) {
    if (p->bottom == (u32 *)p->curr_cmd) {
        return 0;
    }
    switch ((u32)p->curr_cmd & 3) {
    case 0:
        return (u32)p->curr_cmd - (u32)p->bottom;
    case 1:
        *p->curr_cmd++ = 0;
    case 2:
        *p->curr_cmd++ = 0;
    case 3:
        *p->curr_cmd++ = 0;
    }
    if (p->param0_cmd_flg) {
        *p->curr_param++ = 0;
        p->param0_cmd_flg = 0;
    }
    p->curr_cmd = (u8 *)p->curr_param;
    return (u32)p->curr_param - (u32)p->bottom;
}

