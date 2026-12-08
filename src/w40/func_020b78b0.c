#include <nitro/types.h>

typedef struct {
    u8 pad[0x10];
    void *buf;
    s32 len;
    s32 a3;
    s32 a4;
} UnkStruct_Msg;

UnkStruct_Msg *func_020b6fb4(void *func, void *sock, s32 flag);
s32 func_020b7088(void *sock, UnkStruct_Msg *msg);
s32 func_020b78dc(void *msg);

#pragma thumb on

s32 func_020b78b0(void *s, void *buf, s32 len, s32 a3, s32 a4) {
    UnkStruct_Msg *msg = func_020b6fb4(func_020b78dc, s, 1);
    msg->buf = buf;
    msg->len = len;
    msg->a3 = a3;
    msg->a4 = a4;
    return func_020b7088(s, msg);
}

#pragma thumb reset
