#include <nitro/types.h>

typedef struct {
    u32 mask;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u8 fc;
    u8 fd;
    u8 fe;
    u8 ff;
} UnkParam_020df0e8;

void func_020d5074(u32 data, void *dst, u32 size);
s32 func_020def88(void *cb, u16 *recvBuf, s32 recvSize, u16 *sendBuf, u16 sendSize, const void *tmp);

#pragma thumb on
s32 func_020df0e8(void *cb, u16 *recvBuf, s32 recvSize, u16 *sendBuf, u16 sendSize, u16 a) {
    UnkParam_020df0e8 p;

    func_020d5074(0, &p, 0x10);
    p.mask = 3;
    p.f4 = a;
    p.f6 = a;
    return func_020def88(cb, recvBuf, recvSize, sendBuf, sendSize, &p);
}
#pragma thumb reset
