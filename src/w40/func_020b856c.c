#include <nitro/types.h>
#include <w40/soc.h>

typedef struct {
    u8 pad[0x48];
    u32 sendSize;
    u8 *sendBuf;
    u8 pad2[4];
    u32 recvSize;
    u8 *recvBuf;
    u8 pad3[0x44];
} UnkStruct_020b856c;

void func_020d5174(void *dst, s32 v, u32 n);
void func_020bb3f0(void *cfg);
s32 func_020bc76c(void *arg);
void func_020bb400(void);

#pragma thumb on

s32 func_020b856c(void *arg) {
    UnkStruct_020b856c cfg;
    u8 *buf;
    s32 r;

    if (data_021136cc == NULL) {
        return 0;
    }
    if (arg == NULL) {
        return 0;
    }
    buf = data_021136cc->alloc(0x1708);
    if (buf == NULL) {
        return 0;
    }
    func_020d5174(&cfg, 0, sizeof(cfg));
    cfg.sendBuf = buf;
    cfg.sendSize = 0xb68;
    cfg.recvBuf = buf + 0xb68;
    cfg.recvSize = 0xb68 + 0x36;
    func_020bb3f0(&cfg);
    r = func_020bc76c(arg);
    func_020bb400();
    data_021136cc->free(buf);
    return r;
}

#pragma thumb reset
