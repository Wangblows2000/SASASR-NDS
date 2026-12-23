#include <nitro/types.h>

typedef struct {
    u8 pad[0x38];
    u16 mss;
    u16 win;
} UnkStruct_Tcb;

typedef struct {
    u8 pad[4];
    struct { u8 pad[0xa4]; UnkStruct_Tcb *tcb; } *sock;
} UnkStruct_02129724;

typedef struct {
    u8 pad[0x24];
    s32 mtu;
} UnkStruct_02121be0;

extern UnkStruct_02129724 OSi_ThreadInfo;
extern UnkStruct_02121be0 SOCLiCPSConfig;
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);

#pragma thumb on

static inline s32 GetUnit(UnkStruct_Tcb *tcb) {
    if (tcb != NULL) {
        if (tcb->win != 0 && tcb->mss != 0) {
            s32 n = tcb->win;
            s32 m = tcb->mss;
            s32 lim = SOCLiCPSConfig.mtu;
            if (n > m) {
                n = m;
            }
            if (n > lim) {
                n = lim;
            }
            return n * 2;
        } else {
            return SOCLiCPSConfig.mtu * 2;
        }
    }
    return SOCLiCPSConfig.mtu * 2;
}

s32 SOCLi_GetOptimumSendBufLen(s32 size) {
    UnkStruct_Tcb *tcb = OSi_ThreadInfo.sock->tcb;
    u32 e = OS_DisableInterrupts();
    s32 unit = GetUnit(tcb);

    OS_RestoreInterrupts(e);
    if (unit > 0) {
        s32 q = size / unit;
        if (q > 0) {
            return unit * q;
        }
    }
    return size;
}

#pragma thumb reset
