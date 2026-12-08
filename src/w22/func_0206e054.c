#include <nitro/types.h>
typedef struct {
    u8 *buf;
    u16 bufSize;
    u16 channel;
    u16 maxTime;
    u8 bssid[6];
    u16 scanType;
    u8 pad12[0x32];
    void *cb;
} UnkScan_0206e054;
typedef struct {
    u8 pad0[0xf00];
    u8 buf[0x400];
    UnkScan_0206e054 scan;
    u8 pad1348[0x748];
    s32 state;
} UnkWork_0206e054;
extern UnkWork_0206e054 *data_0211bf58;
void func_020d5174(void *dst, s32 c, u32 n);
u16 func_020de874(void);
u16 func_020de938(void);
void func_0206ddb4(void *arg);
s32 func_020ded24(void (*cb)(void *), UnkScan_0206e054 *p);
#pragma thumb on
s32 func_0206e054(void *cb) {
    s32 r;
    if (cb == NULL) {
        return -1;
    }
    data_0211bf58->scan.buf = data_0211bf58->buf;
    data_0211bf58->scan.bufSize = 0x400;
    data_0211bf58->scan.channel = func_020de874();
    data_0211bf58->scan.maxTime = func_020de938();
    data_0211bf58->scan.scanType = 1;
    func_020d5174(data_0211bf58->scan.bssid, 0xff, 6);
    data_0211bf58->scan.cb = cb;
    data_0211bf58->state = 1;
    r = func_020ded24(func_0206ddb4, &data_0211bf58->scan);
    if (r == 2) {
        r = 0;
    }
    return r;
}
#pragma thumb reset
