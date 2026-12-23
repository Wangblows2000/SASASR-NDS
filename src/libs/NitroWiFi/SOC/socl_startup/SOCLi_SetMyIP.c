/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 SOCLiConfigPtr[];
extern u8 CPSMyIp[];
extern u8 CPSNetMask[];
extern u8 CPSGatewayIp[];
extern u8 CPSDnsIp[];
extern u8 SOCLiYieldWait[];

s32 SOCLi_SetMyIP(void) {
    s32 t0 = *(u32 *)SOCLiConfigPtr;
    *(u32 *)CPSMyIp = *(u32 *)((u8 *)*(u32 *)SOCLiConfigPtr + 0x4);
    *(u32 *)CPSNetMask = *(u32 *)((u8 *)t0 + 0x8);
    *(u32 *)CPSGatewayIp = *(u32 *)((u8 *)t0 + 0xc);
    *(u32 *)CPSDnsIp = *(u32 *)((u8 *)t0 + 0x10);
    *(u32 *)((u8 *)CPSDnsIp + 0x4) = *(u32 *)((u8 *)t0 + 0x14);
    s32 t1 = (2 | *(u32 *)((u8 *)SOCLiYieldWait + 0x8));
    *(u32 *)((u8 *)SOCLiYieldWait + 0x8) = t1;
    return t1;
}

#pragma thumb reset
