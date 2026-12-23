#include <nitro/types.h>

typedef struct {
    u8 pad[0xaf];
    s8 type;
} UnkStruct_Sock;

s32 SOCLi_ExecReadCommand(UnkStruct_Sock *s, void *buf, s32 len, s32 a3, s32 a4);
s32 SOCLi_CopyCPSBuffer(UnkStruct_Sock *s, void *buf, s32 len, s32 a3, s32 a4);

#pragma thumb on

s32 SOCLi_ReadBuffer(UnkStruct_Sock *s, void *buf, s32 len, s32 a3, s32 a4, s32 flags) {
    s32 ret;

    if (s->type == 4) {
        return SOCLi_ExecReadCommand(s, buf, len, a3, a4);
    }
    ret = SOCLi_CopyCPSBuffer(s, buf, len, a3, a4);
    if (ret == -6 && (flags & 1)) {
        ret = SOCLi_ExecReadCommand(s, buf, len, a3, a4);
    }
    return ret;
}

#pragma thumb reset
