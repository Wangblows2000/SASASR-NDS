#include <nitro/types.h>

typedef struct {
    u8 pad[0x10];
    void *buf;
    s32 len;
    s32 a3;
    s32 a4;
} UnkStruct_Msg;

UnkStruct_Msg *SOCLi_CreateCommandPacket(void *func, void *sock, s32 flag);
s32 SOCLi_ExecCommandPacketInRecvPipe(void *sock, UnkStruct_Msg *msg);
s32 SOCLi_ReadCallBack(void *msg);

#pragma thumb on

s32 SOCLi_ExecReadCommand(void *s, void *buf, s32 len, s32 a3, s32 a4) {
    UnkStruct_Msg *msg = SOCLi_CreateCommandPacket(SOCLi_ReadCallBack, s, 1);
    msg->buf = buf;
    msg->len = len;
    msg->a3 = a3;
    msg->a4 = a4;
    return SOCLi_ExecCommandPacketInRecvPipe(s, msg);
}

#pragma thumb reset
