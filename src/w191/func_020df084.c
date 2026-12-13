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
} UnkParam_020df084;

void func_020d5074(u32 data, void *dst, u32 size);
s32 func_020def88(void *cb, u16 *recvBuf, s32 recvSize, u16 *sendBuf, u16 sendSize, const void *tmp);

#pragma thumb on
s32 func_020df084(void *cb, u16 *recvBuf, s32 recvSize, u16 *sendBuf, u16 sendSize, u16 a, u16 b, BOOL c, BOOL d, BOOL e, BOOL f) {
    UnkParam_020df084 p;

    func_020d5074(0, &p, 0x10);
    p.mask = 0x1e03;
    p.f4 = a;
    p.f6 = a;
    p.fa = b;
    p.fc = c;
    p.fd = d;
    p.fe = f;
    if (e && a) {
        p.mask |= 4;
        p.f8 = a;
    }
    return func_020def88(cb, recvBuf, recvSize, sendBuf, sendSize, &p);
}
#pragma thumb reset
