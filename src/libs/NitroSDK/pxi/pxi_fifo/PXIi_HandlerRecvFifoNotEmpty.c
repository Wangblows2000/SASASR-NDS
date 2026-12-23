#include <nitro/types.h>

typedef struct {
    u32 tag : 5;
    u32 err : 1;
    u32 data : 26;
} UnkPxiMsg;

typedef void (*PxiCb)(u32 tag, u32 data, BOOL err);

extern PxiCb FifoRecvCallbackTable[32];
u32 OS_DisableInterrupts(void);
u32 OS_RestoreInterrupts(u32 e);

static inline s32 PxiRecv(UnkPxiMsg *m) {
    u32 e;
    if (*(vu16 *)0x04000184 & 0x4000) {
        *(vu16 *)0x04000184 |= 0xc000;
        return -3;
    }
    e = OS_DisableInterrupts();
    if (*(vu16 *)0x04000184 & 0x100) {
        OS_RestoreInterrupts(e);
        return -4;
    }
    *(u32 *)m = *(vu32 *)0x04100000;
    OS_RestoreInterrupts(e);
    return 0;
}

static inline s32 PxiSend(u32 m) {
    u32 e;
    if (*(vu16 *)0x04000184 & 0x4000) {
        *(vu16 *)0x04000184 |= 0xc000;
        return -1;
    }
    e = OS_DisableInterrupts();
    if (*(vu16 *)0x04000184 & 2) {
        OS_RestoreInterrupts(e);
        return -2;
    }
    *(vu32 *)0x04000188 = m;
    OS_RestoreInterrupts(e);
    return 0;
}

#pragma thumb on
void PXIi_HandlerRecvFifoNotEmpty(void) {
    UnkPxiMsg m;
    for (;;) {
        s32 r = PxiRecv(&m);
        u32 tag;
        PxiCb cb;
        if (r == -4) {
            break;
        }
        if (r == -3) {
            continue;
        }
        tag = m.tag;
        if (tag == 0) {
            continue;
        }
        cb = FifoRecvCallbackTable[tag];
        if (cb) {
            cb(tag, m.data, m.err);
        } else if (!m.err) {
            m.err = 1;
            PxiSend(*(u32 *)&m);
        }
    }
}
#pragma thumb reset
