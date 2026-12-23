#include <nitro/types.h>
#include "libs/NitroSDK/card/card_rom.h"
#include "engine/Model/AnimState.h"
#include "libs/NitroSDK/card/card_backup.h"
#include "libs/NitroSDK/card/card_common.h"
#include "libs/NitroSDK/card/card_dma.h"
#include "libs/NitroSDK/card/card_pullOut.h"
#include "libs/NitroSDK/card/card_task.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_alarm.h"
#include "libs/NitroSDK/os/os_boot_type.h"
#include "libs/NitroSDK/os/os_interrupt.h"
#include "libs/NitroSDK/os/os_spinLock.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_tcm.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/os/os_valarm.h"

typedef struct UnkDmaOps_020ca17c UnkDmaOps_020ca17c;
typedef struct UnkRomReq_020ca17c UnkRomReq_020ca17c;
typedef struct UnkRom_02128e40 UnkRom_02128e40;
typedef struct UnkRom_02128f80_CARDi_OnReadCard UnkRom_02128f80_CARDi_OnReadCard;
typedef struct UnkRom_02128f80_CARDi_ReadRomWithDMA UnkRom_02128f80_CARDi_ReadRomWithDMA;
typedef struct W71Card W71Card;
typedef struct W71DmaIf W71DmaIf;

struct UnkDmaOps_020ca17c {
    void (*copy)(u32 ch, u32 src, u32 dst, u32 len);
    void (*stop)(u32 ch);
};

/* card ROM read request */
struct UnkRomReq_020ca17c {
    u32 pad0;
    void (*cb)(u32 arg); /* 0x04 */
    u32 arg;             /* 0x08 */
    u32 src;             /* 0x0c */
    u32 dst;             /* 0x10 */
    u32 len;             /* 0x14 */
};

struct UnkRom_02128e40 {
    u32 src;   /* 0x00 */
    u32 dst;   /* 0x04 */
    u32 dmaCh; /* 0x08 */
    UnkDmaOps_020ca17c *dma; /* 0x0c */
};

struct UnkRom_02128f80_CARDi_OnReadCard {
    u32 pad0[2];
    UnkRomReq_020ca17c *req; /* 0x08 */
};

struct W71DmaIf {
    void (*f0)(u32);
    void (*stop)(u32);   /* 0x04 */
};

struct W71Card {
    u32 *cmd;      /* 0x00 */
    u32 flags;     /* 0x04 */
    u32 prio;      /* 0x08 */
    u32 fc;        /* 0x0c */
    u32 f10;       /* 0x10 */
    s32 lockId;    /* 0x14 */
    s32 lockCount; /* 0x18 */
    u8 queue[8];   /* 0x1c */
    s32 lockMode;  /* 0x24 */
    u8 thread[0x4e8 - 0x28]; /* 0x28 */
    void (*task)(struct W71Card *); /* 0x4e8 */
    void (*cb)(void *);  /* 0x4ec */
    void *cbArg;         /* 0x4f0 */
    u8 busyQueue[8];     /* 0x4f4 */
    u32 src;             /* 0x4fc */
    u32 dst;             /* 0x500 */
    u32 len;             /* 0x504 */
    s32 dma;             /* 0x508 */
    W71DmaIf *dmaIf;     /* 0x50c */
};

struct UnkRom_02128f80_CARDi_ReadRomWithDMA {
    u32 pad0[2];
    FSDateTime *req; /* 0x08 */
};

#pragma thumb on

#define BSWAP32_020c9ef0(x) ((((x) & 0xff000000) >> 24) | (((x) & 0x00ff0000) >> 8) | (((x) & 0x0000ff00) << 8) | ((x) << 24))

void CARDi_SetRomOp(u32 hi, u32 lo) {
    u32 a = (lo >> 8) | (hi << 24);
    u32 b = lo << 24;
    while (*(vu32 *)0x040001a4 & 0x80000000) {
    }
    *(vu16 *)0x040001a0 = (u16)((*(vu16 *)0x040001a0 & ~0x2000) | 0xc000);
    *(vu32 *)0x040001a8 = BSWAP32_020c9ef0(a);
    *(vu32 *)0x040001ac = BSWAP32_020c9ef0(b);
}

void CARDi_SetRomOpReadPage1(s32 p0) {
    CARDi_SetRomOp(0xb7, p0);
    *(volatile u32 *)0x40001a4 = ((*(u32 *)0x2fffae0 & 0xf8ffffff) | 0xa1000000);
}

u32 CARDi_ReadRomIDCore(void) {
    CARDi_SetRomOp(0xb8, 0);
    *(vu32 *)0x040001a4 = ((*(u32 *)0x02fffae0 & ~0x07000000) | 0xa7000000) & ~0x1fff;
    while (!(*(vu32 *)0x040001a4 & 0x00800000)) {
    }
    return *(vu32 *)0x04100010;
}

u32 CARDi_ReadRomStatusCore(void) {
    if (!(*(u32 *)0x02fffc00 & 0x20000000)) {
        return 0x20;
    }
    CARDi_SetRomOp(0xd6, 0);
    *(vu32 *)0x040001a4 = ((*(u32 *)0x02fffae0 & ~0x07000000) | 0xa7000000) & ~0x1fff;
    while (!(*(vu32 *)0x040001a4 & 0x00800000)) {
    }
    return *(vu32 *)0x04100010;
}

void CARDi_RefreshRom(u32 mask) {
    if (CARDi_ReadRomStatusCore() & mask) {
        CARDi_RefreshRomCore();
        while (!(CARDi_ReadRomStatusCore() & 0x20)) {
            if ((*(void * *)OSi_IsThreadInitialized) != 0 && OS_IsAlarmAvailable()) {
                OS_Sleep(1);
            }
        }
    }
}

void CARDi_RefreshRomCore(void) {
    CARDi_SetRomOp(0xb5, 0);
    *(vu32 *)0x040001a4 = ((*(u32 *)0x02fffae0 & ~0x07000000) | 0xa0000000) & ~0x1fff;
    while (*(vu32 *)0x040001a4 & 0x80000000) {
    }
}

#pragma thumb reset

#pragma optimization_level 2
#define REG_CARDCNT_020ca0a4 (*(vu32 *)0x040001a4)
#define REG_CARDDATA_020ca0a4 (*(vu32 *)0x04100010)

#pragma opt_propagation off
#pragma thumb on
static inline void ReadData_020ca0a4(u32 *buf)
{
    u32 i = 0;
    u32 cnt;
    do {
        cnt = REG_CARDCNT_020ca0a4;
        if (cnt & 0x800000) {
            u32 d = REG_CARDDATA_020ca0a4;
            if (i < 0x80) {
                buf[i++] = d;
            }
        }
    } while (cnt & 0x80000000);
}

u32 CARDi_ReadRomWithCPU(void *unused, void *dst, u32 src, u32 len)
{
    u32 total = len;
    u32 cached = sCachedPageOffset_card_rom;

    while (len != 0) {
        u32 *buf = dst;
        u32 n = 0x200;
        u32 page = src & ~0x1ff;

        if (page == cached) {
            buf = (u32 *)sCachePage_card_rom;
        } else {
            if (page != src || ((u32)dst & 3) != 0 || len < n) {
                cached = page;
                buf = (u32 *)sCachePage_card_rom;
            }
            CARDi_SetRomOpReadPage1(page);
            ReadData_020ca0a4(buf);
        }
        if (buf == (u32 *)sCachePage_card_rom) {
            u32 ofs = src - page;
            n = 0x200 - ofs;
            if (len <= n) {
                n = len;
            }
            MI_CpuCopy8(sCachePage_card_rom + ofs, dst, n);
        }
        dst = (u8 *)dst + n;
        src += n;
        len -= n;
    }
    CARDi_ReadRomIDCore();
    ((void (*)(void))CARDi_CheckPulledOutCore)();
    sCachedPageOffset_card_rom = cached;
    return total;
}
#pragma thumb reset
#pragma optimization_level reset
#pragma opt_propagation reset

#pragma thumb on

void CARDi_OnReadCard(void) {
    UnkRomReq_020ca17c *req = (*(UnkRom_02128f80_CARDi_OnReadCard *)sRomStat_card_rom).req;
    if (req != 0) {
        req->src += 0x200;
        req->dst += 0x200;
        if ((req->len -= 0x200) != 0) {
            CARDi_SetRomOpReadPage1(req->src);
            return;
        }
        (*(UnkRom_02128e40 *)data_02128e40).dma->stop((*(UnkRom_02128e40 *)data_02128e40).dmaCh);
        OS_DisableIrqMask(0x80000);
        OS_ResetRequestIrqMask(0x80000);
        (*(UnkRom_02128f80_CARDi_OnReadCard *)sRomStat_card_rom).req = 0;
        CARDi_ReadRomIDCore();
        ((void (*)(void))CARDi_CheckPulledOutCore)();
        if (req->cb != 0) {
            req->cb(req->arg);
        }
    }
}

#pragma thumb reset

/* card ROM read request */

#pragma thumb on

void CARDi_ReadRomWithDMA(FSDateTime *req) {
    u32 en = OS_DisableInterrupts();
    (*(UnkRom_02128f80_CARDi_ReadRomWithDMA *)sRomStat_card_rom).req = req;
    OS_SetIrqFunction(0x80000, CARDi_OnReadCard);
    OS_ResetRequestIrqMask(0x80000);
    OS_EnableIrqMask(0x80000);
    OS_RestoreInterrupts(en);
    (*(UnkRom_02128e40 *)data_02128e40).dma->copy((*(UnkRom_02128e40 *)data_02128e40).dmaCh, 0x04100010, req->minute, 0x200);
    CARDi_SetRomOpReadPage1(req->hour);
}

void CARDi_ReadEnd(void) {
    CARDi_ReadRomIDCore();
    ((s32 (*)())CARDi_CheckPulledOutCore)();
    CARDi_RefreshRom(8);
    s32 t0 = *(u32 *)cardi_common;
    *(u32 *)t0 = 0;
    ((s32 (*)())CARDi_EndTask)(cardi_common, t0, 0);
}

static inline BOOL outItcm_020ca258(u32 a, u32 len) {
    BOOL r = TRUE;
    if (a + len > (u32)Mtx33_FromEuler && a < 0x02000000) {
        r = FALSE;
    }
    return r;
}

static inline BOOL outDtcm_020ca258(u32 a, u32 len) {
    BOOL r = TRUE;
    if (a + len > OS_GetDTCMAddress() && a < OS_GetDTCMAddress() + 0x4000) {
        r = FALSE;
    }
    return r;
}

BOOL CARDi_IsRomDmaAvailable(u32 dma, u32 src, u32 dst, u32 len) {
    BOOL ret = FALSE;
    BOOL ok1 = FALSE;
    BOOL ok0 = FALSE;
    if (dma <= 3 && len != 0 && !(src & 0x1f) && outItcm_020ca258(src, len)) {
        ok0 = TRUE;
    }
    if (ok0 && outDtcm_020ca258(src, len)) {
        ok1 = TRUE;
    }
    if (ok1 && !((dst | len) & 0x1ff)) {
        ret = TRUE;
    }
    return ret;
}

void CARDi_ReadRomSyncCore(s32 p0) {
    ((s32 (*)())*(u32 *)((u8 *)sRomStat_card_rom + 0xc))(0, *(u32 *)((u8 *)p0 + 0x500), *(u32 *)((u8 *)p0 + 0x4fc), *(u32 *)((u8 *)p0 + 0x504));
    CARDi_ReadRomIDCore();
    ((s32 (*)())CARDi_CheckPulledOutCore)();
    CARDi_RefreshRom(8);
    *(u32 *)*(u32 *)cardi_common = 0;
}

#pragma thumb reset

/* full layout of the card context at cardi_common (see include/w46/card.h) */

/* rom read state at sRomStat_card_rom */

#pragma thumb on

void CARDi_ReadRom(u32 dma, u32 src, u32 dst, u32 len, void (*cb)(void *), void *arg, BOOL async) {
    W71Card *c = (W71Card *)&cardi_common;
    CARD_CheckEnabled();
    if (!(CARDi_GetAccessLevel() & 4)) {
        OS_Terminate();
    }
    CARDi_WaitTask((UnkCard_02128940 *)c, TRUE, cb, arg);
    c->dmaIf = (W71DmaIf *)CARDi_GetDmaInterface(dma);
    c->dma = c->dmaIf ? (s32)(dma & 3) : -1;
    if ((u32)c->dma <= 3) {
        c->dmaIf->stop(c->dma);
    }
    src += (*(CARDRomStat *)sRomStat_card_rom).base;
    c->src = src;
    c->dst = dst;
    c->len = len;
    (*(CARDRomStat *)sRomStat_card_rom).dmaRead.callback = (void *)CARDi_ReadEnd;
    (*(CARDRomStat *)sRomStat_card_rom).dmaRead.arg = 0;
    (*(CARDRomStat *)sRomStat_card_rom).dmaRead.src = src;
    (*(CARDRomStat *)sRomStat_card_rom).dmaRead.dst = dst;
    (*(CARDRomStat *)sRomStat_card_rom).dmaRead.len = len;
    (*(CARDRomStat *)sRomStat_card_rom).dmaRead.unk_18 = 0;
    if ((*(CARDRomStat *)sRomStat_card_rom).readFunc == (void *)CARDi_ReadRomWithCPU && CARDi_IsRomDmaAvailable(c->dma, dst, src, len)) {
        u32 en = OS_DisableInterrupts();
        if ((*(CARDRomStat *)sRomStat_card_rom).isIcFlushEnabled) {
            CARDi_InvalidateICache(c->dst, c->len, c->fc);
        }
        if (((u32 *)&sCachedPageOffset_card_rom)[1]) {
            CARDi_InvalidateDCache(c->dst, c->len, c->f10);
        }
        OS_RestoreInterrupts(en);
        CARDi_ReadRomWithDMA((FSDateTime *)data_02128f90);
        if (!async) {
            CARD_WaitRomAsync();
        }
    } else {
        if ((*(CARDRomStat *)sRomStat_card_rom).isIcFlushEnabled) {
            CARDi_InvalidateICache(c->dst, c->len, c->fc);
        }
        ((BOOL (*)(void (*)(W71Card *), BOOL))CARDi_ExecuteTask)(((void (*)(W71Card *))CARDi_ReadRomSyncCore), async);
    }
}

void CARDi_InitRom(void) {
    *(u32 *)((u8 *)sRomStat_card_rom + 0xc) = (u32)CARDi_ReadRomWithCPU;
    s32 t0 = ((s32 (*)())OS_GetBootType)(sRomStat_card_rom, (u32)CARDi_ReadRomWithCPU);
    if (t0 == 1) {
        s32 t1 = CARD_GetOwnRomHeader();
        s32 t2 = *(u32 *)(t1 + 0x80);
        if (t2 != 0) {
            s32 t3 = ((s32 (*)())OS_GetLockID)(t2);
            ((s32 (*)())CARD_LockRom)(((u32)(t3 << 0x10) >> 0x10));
            s32 t4 = CARD_GetOwnRomHeader();
            CARDi_ReadRomWithCPU(0, sOwnSignature_card_rom, *(u32 *)(t4 + 0x80), 0x88);
            CARD_UnlockRom(((u32)(t3 << 0x10) >> 0x10));
            ((s32 (*)())OS_ReleaseLockID)(((u32)(t3 << 0x10) >> 0x10));
        }
    }
}

void CARD_WaitRomAsync(void) {
    CARDi_WaitAsync();
}

s32 CARDi_GetOwnSignature(void) {
    return (s32)sOwnSignature_card_rom;
}

#pragma thumb reset

