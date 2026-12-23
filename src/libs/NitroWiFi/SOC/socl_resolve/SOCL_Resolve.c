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

void MI_CpuFill8(void *dst, s32 v, u32 n);
void CPS_SocRegister(void *cfg);
s32 CPS_Resolve(void *arg);
void CPS_SocUnRegister(void);

#pragma thumb on

s32 SOCL_Resolve(void *arg) {
    UnkStruct_020b856c cfg;
    u8 *buf;
    s32 r;

    if (SOCLiConfigPtr == NULL) {
        return 0;
    }
    if (arg == NULL) {
        return 0;
    }
    buf = SOCLiConfigPtr->alloc(0x1708);
    if (buf == NULL) {
        return 0;
    }
    MI_CpuFill8(&cfg, 0, sizeof(cfg));
    cfg.sendBuf = buf;
    cfg.sendSize = 0xb68;
    cfg.recvBuf = buf + 0xb68;
    cfg.recvSize = 0xb68 + 0x36;
    CPS_SocRegister(&cfg);
    r = CPS_Resolve(arg);
    CPS_SocUnRegister();
    SOCLiConfigPtr->free(buf);
    return r;
}

#pragma thumb reset
