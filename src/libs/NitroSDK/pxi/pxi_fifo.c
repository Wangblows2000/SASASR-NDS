#include <nitro/types.h>
#include "libs/NitroSDK/pxi/pxi_fifo.h"
#include "libs/NitroSDK/os/os_interrupt.h"
#include "libs/NitroSDK/os/os_system.h"

typedef struct UnkPxiMsg UnkPxiMsg;
typedef struct UnkStruct_02fffc00 UnkStruct_02fffc00;

struct UnkStruct_02fffc00 {
    u8 pad[0x388];
    u32 ready[2];
};

struct UnkPxiMsg {
    u32 tag : 5;
    u32 err : 1;
    u32 data : 26;
};

static inline s32 GetRemote(void) { return *(vu16 *)0x04000180 & 0xf; }

#pragma thumb on
void PXI_InitFifo(void) {
    UnkStruct_02fffc00 *w = (UnkStruct_02fffc00 *)0x02fffc00;
    u32 e = OS_DisableInterrupts();
    if (FifoCtrlInit == 0) {
        s32 i;
        FifoCtrlInit = 1;
        w->ready[0] = 0;
        for (i = 0; i < 32; i++) {
            FifoRecvCallbackTable[i] = 0;
        }
        *(vu16 *)0x04000184 = 0xc408;
        OS_ResetRequestIrqMask(0x40000);
        OS_SetIrqFunction(0x40000, PXIi_HandlerRecvFifoNotEmpty);
        OS_EnableIrqMask(0x40000);
        for (i = 0; ; i++) {
            s32 remote = GetRemote();
            s32 timeout;
            *(vu16 *)0x04000180 = remote << 8;
            if (remote == 0 && i > 4) {
                break;
            }
            for (timeout = 1000; (*(vu16 *)0x04000180 & 0xf) == remote; timeout--) {
                if (timeout <= 0) {
                    i = 0;
                    break;
                }
            }
        }
    }
    OS_RestoreInterrupts(e);
}

void PXI_SetFifoRecvCallback(u32 tag, PxiCb cb) {
    UnkStruct_02fffc00 *w = (UnkStruct_02fffc00 *)0x02fffc00;
    u32 e = OS_DisableInterrupts();
    FifoRecvCallbackTable[tag] = cb;
    if (cb) {
        w->ready[0] |= 1 << tag;
    } else {
        w->ready[0] &= ~(1 << tag);
    }
    OS_RestoreInterrupts(e);
}

BOOL PXI_IsCallbackReady(u32 tag, u32 proc) {
    u32 mask = 1 << tag;
    UnkStruct_02fffc00 *w = (UnkStruct_02fffc00 *)0x02fffc00;
    return (w->ready[proc] & mask) ? TRUE : FALSE;
}

s32 PXI_SendWordByFifo(u32 tag, u32 data, BOOL err) {
    UnkPxiMsg m;
    u32 e;
    m.tag = tag;
    m.err = err;
    m.data = data;
    if (*(vu16 *)0x04000184 & 0x4000) {
        *(vu16 *)0x04000184 |= 0xc000;
        return -1;
    }
    e = OS_DisableInterrupts();
    if (*(vu16 *)0x04000184 & 2) {
        OS_RestoreInterrupts(e);
        return -2;
    }
    *(vu32 *)0x04000188 = *(u32 *)&m;
    OS_RestoreInterrupts(e);
    return 0;
}
#pragma thumb reset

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

