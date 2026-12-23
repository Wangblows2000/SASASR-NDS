/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void SOCLi_BindCallBack();
s32 SOCLi_CreateCommandPacket();
s32 SOCLi_ExecCommandPacketInRecvPipe();

s32 SOCLi_ExecBindCommand(s32 p0) {
    s32 t0 = SOCLi_CreateCommandPacket((u32)SOCLi_BindCallBack, p0, *(s8 *)((u8 *)p0 + 0xae));
    if (t0 == 0) {
        return -33;
    }
    *(u16 *)((u8 *)t0 + 0x10) = *(u16 *)((u8 *)p0 + 0xb0);
    *(u16 *)((u8 *)t0 + 0x12) = *(u16 *)((u8 *)p0 + 0xb2);
    *(u32 *)((u8 *)t0 + 0x14) = *(u32 *)((u8 *)p0 + 0xb4);
    s32 t1 = (*(s16 *)((u8 *)p0 + 0xac) | 2);
    *(u16 *)((u8 *)p0 + 0xac) = t1;
    s32 t2 = SOCLi_ExecCommandPacketInRecvPipe(p0, t0, t1);
    return t2;
}

#pragma thumb reset
