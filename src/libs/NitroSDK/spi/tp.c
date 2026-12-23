#include <nitro/types.h>
#include "libs/NitroSDK/spi/tp.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/pxi/pxi_fifo.h"
#include "libs/NitroSDK/pxi/pxi_init.h"
#include "libs/NitroSDK/snd/snd_command.h"

typedef struct UnkSysInfo_020d9ce4 UnkSysInfo_020d9ce4;
typedef union UnkTpRaw_020d9b34 UnkTpRaw_020d9b34;
typedef struct W188TpCalib W188TpCalib;
typedef struct W188TpState_TP_Init W188TpState_TP_Init;
typedef struct W188TpState_TP_SetCalibrateParam W188TpState_TP_SetCalibrateParam;

struct UnkSysInfo_020d9ce4 {
    u8 _0[0x58];
    u16 x1;   /* 0x58 */
    u16 y1;   /* 0x5a */
    u8 dx1;   /* 0x5c */
    u8 dy1;   /* 0x5d */
    u16 x2;   /* 0x5e */
    u16 y2;   /* 0x60 */
    u8 dx2;   /* 0x62 */
    u8 dy2;   /* 0x63 */
};

struct W188TpCalib {
    s32 x0;          /* 0x1c */
    s32 xDot;        /* 0x20 */
    s32 xDotInv;     /* 0x24 */
    s32 y0;          /* 0x28 */
    s32 yDot;        /* 0x2c */
    s32 yDotInv;     /* 0x30 */
};

/* touch-panel state at sWork_tp */
struct W188TpState_TP_Init {
    u16 init;                                  /* 0x00 */
    u16 _02;
    void (*cb)(u32 cmd, u32 result, u32 arg);  /* 0x04 */
    TPData cur;                          /* 0x08 */
    u16 idx;                                   /* 0x10 */
    u16 freq;                                  /* 0x12 */
    TPData *buf;                         /* 0x14 */
    u16 n;                                     /* 0x18 */
    u16 _1a;
    W188TpCalib calib;                         /* 0x1c */
    u16 calibOn;                               /* 0x34 */
    u16 state;                                 /* 0x36 */
    u16 err;                                   /* 0x38 */
    u16 busy;                                  /* 0x3a */
};

struct W188TpState_TP_SetCalibrateParam {
    u16 init;                                  /* 0x00 */
    u16 _02;
    void (*cb)(u32 cmd, u32 result, u32 arg);  /* 0x04 */
    TPData cur;                          /* 0x08 */
    u16 idx;                                   /* 0x10 */
    u16 freq;                                  /* 0x12 */
    TPData *buf;                         /* 0x14 */
    u16 n;                                     /* 0x18 */
    u16 _1a;
    SNDCommand calib;                         /* 0x1c */
    u16 calibOn;                               /* 0x34 */
    u16 state;                                 /* 0x36 */
    u16 err;                                   /* 0x38 */
    u16 busy;                                  /* 0x3a */
};

union UnkTpRaw_020d9b34 {
    u16 h[2];
    struct {
        u32 x : 12;
        u32 y : 12;
        u32 touch : 1;
        u32 validity : 2;
        u32 : 5;
    } b;
};

#define TP_RAW ((vu16 *)0x02ffffaa)

static inline void ReadRaw(TPData *e) {
    UnkTpRaw_020d9b34 raw;
    raw.h[0] = TP_RAW[0];
    raw.h[1] = TP_RAW[1];
    e->x = raw.b.x;
    e->y = raw.b.y;
    e->touch = (u8)raw.b.touch;
    e->validity = (u8)raw.b.validity;
}

#pragma thumb on
void TPi_TpCallback(u32 tag, u32 data, BOOL err) {
    u16 d = data;
    u16 cmd = (d & 0x7f00) >> 8;
    TPWork *st = &sWork_tp;
    u32 res;

    if (err) {
        st->errorFlags |= (u16)(1 << cmd);
        if (st->callback != NULL) {
            st->callback(cmd, 4, 0);
        }
        return;
    }
    if (cmd == 0x10) {
        if (++st->index >= st->bufSize) {
            st->index = 0;
        }
        ReadRaw(&st->samplingBufs[st->index]);
        if (st->callback != NULL) {
            st->callback(cmd, 0, (u8)st->index);
        }
        return;
    }
    if (!(data & 0x1000000)) {
        return;
    }
    switch ((u8)d) {
    case 0:
        switch (cmd) {
        case 0:
            ReadRaw(&sWork_tp.buffer);
            st->state = 0;
            break;
        case 1:
            st->state = 2;
            break;
        case 2:
            st->state = 0;
            break;
        }
        st->busyFlags &= (u16)~(1 << cmd);
        if (st->callback != NULL) {
            st->callback(cmd, 0, 0);
        }
        return;
    case 4:
        res = 3;
        goto fail;
    case 2:
        res = 1;
        goto fail;
    case 3:
        res = 2;
    fail:
        st->errorFlags |= (u16)(1 << cmd);
        st->busyFlags &= (u16)~(1 << cmd);
        if (st->callback != NULL) {
            st->callback(cmd, (u8)res, 0);
        }
        return;
    default:
        OS_Terminate();
        return;
    }
}
#pragma thumb reset

/* touch-panel sample */

#pragma thumb on
void TP_Init(void) {
    W188TpState_TP_Init *st = (W188TpState_TP_Init *)&sWork_tp;
    if (st->init) {
        return;
    }
    st->init = 1;
    PXI_Init();
    st->idx = 0;
    st->cb = NULL;
    st->buf = NULL;
    st->state = 0;
    st->calibOn = 0;
    st->busy = 0;
    st->err = 0;
    while (!PXI_IsCallbackReady(6, 1)) {
    }
    PXI_SetFifoRecvCallback(6, TPi_TpCallback);
}

BOOL TP_GetUserInfo(TPCalibrateParam *p) {
    UnkSysInfo_020d9ce4 *info = (UnkSysInfo_020d9ce4 *)0x02fffc80;
    u16 x1 = info->x1;
    u16 y1 = info->y1;
    u8 dx1 = info->dx1;
    u8 dy1 = info->dy1;
    u16 x2 = info->x2;
    u16 y2 = info->y2;
    u8 dx2 = info->dx2;
    u8 dy2 = info->dy2;

    if ((x1 == 0 && x2 == 0 && y1 == 0 && y2 == 0) ||
        TP_CalcCalibrateParam(p, x1, y1, dx1, dy1, x2, y2, dx2, dy2) != 0) {
        p->x0 = 0;
        p->y0 = 0;
        p->xDotSize = 0;
        p->yDotSize = 0;
        return TRUE;
    }
    return TRUE;
}
#pragma thumb reset

/* touch-panel sample */

/* touch-panel state at sWork_tp */

/* w14: ARM9 hardware divider access (registers 0x04000280..0x040002ac). */

#define W14_DIVCNT   (*(volatile u16 *)0x04000280)
#define W14_NUMER32  (*(volatile u32 *)0x04000290)
#define W14_NUMER64  (*(volatile u64 *)0x04000290)
#define W14_DENOM64  (*(volatile u64 *)0x04000298)
#define W14_RESULT32 (*(s32 *)0x040002a0)
#define W14_RESULT64 (*(u64 *)0x040002a0)
#define W14_REM32    (*(volatile u32 *)0x040002a8)
#define W14_DIV_BUSY 0x8000

static inline void HwDivWait_w14(void)
{
    while (W14_DIVCNT & W14_DIV_BUSY) {
    }
}

static inline void HwDiv32_w14(u32 n, u32 d)
{
    W14_DIVCNT = 0;
    W14_NUMER32 = n;
    W14_DENOM64 = d;
}

static inline s32 HwDivResult32_w14(void)
{
    HwDivWait_w14();
    return W14_RESULT32;
}

#pragma thumb on
void TP_SetCalibrateParam(const TPCalibrateParam *p) {
    u32 e;
    s32 inv;

    if (p == NULL) {
        (*(W188TpState_TP_SetCalibrateParam *)&sWork_tp).calibOn = 0;
        return;
    }
    e = OS_DisableInterrupts();
    if (p->xDotSize != 0) {
        HwDiv32_w14(0x10000000, p->xDotSize);
        (*(W188TpState_TP_SetCalibrateParam *)&sWork_tp).calib.next = (SNDCommand *)p->x0;
        (*(W188TpState_TP_SetCalibrateParam *)&sWork_tp).calib.id = p->xDotSize;
        inv = HwDivResult32_w14();
    } else {
        (*(W188TpState_TP_SetCalibrateParam *)&sWork_tp).calib.next = 0;
        (*(W188TpState_TP_SetCalibrateParam *)&sWork_tp).calib.id = 0;
        inv = 0;
    }
    (*(W188TpState_TP_SetCalibrateParam *)&sWork_tp).calib.arg[0] = inv;
    if (p->yDotSize != 0) {
        HwDiv32_w14(0x10000000, p->yDotSize);
        (*(W188TpState_TP_SetCalibrateParam *)&sWork_tp).calib.arg[1] = p->y0;
        (*(W188TpState_TP_SetCalibrateParam *)&sWork_tp).calib.arg[2] = p->yDotSize;
        inv = HwDivResult32_w14();
    } else {
        (*(W188TpState_TP_SetCalibrateParam *)&sWork_tp).calib.arg[1] = 0;
        (*(W188TpState_TP_SetCalibrateParam *)&sWork_tp).calib.arg[2] = 0;
        inv = 0;
    }
    (*(W188TpState_TP_SetCalibrateParam *)&sWork_tp).calib.arg[3] = inv;
    OS_RestoreInterrupts(e);
    (*(W188TpState_TP_SetCalibrateParam *)&sWork_tp).calibOn = 1;
}
#pragma thumb reset

/* touch-panel sample */

/* touch-panel state at sWork_tp */

#pragma thumb on
void TP_RequestSamplingAsync(void) {
    u32 e = OS_DisableInterrupts();
    BOOL ok = FALSE;

    if (PXI_SendWordByFifo(6, 0x03000000, 0) >= 0) {
        ok = TRUE;
    }
    if (!ok) {
        OS_RestoreInterrupts(e);
        sWork_tp.errorFlags |= 1;
        if (sWork_tp.callback != NULL) {
            sWork_tp.callback(0, 4, 0);
        }
        return;
    }
    sWork_tp.busyFlags |= 1;
    sWork_tp.errorFlags &= (u16)~1;
    OS_RestoreInterrupts(e);
}

s32 TP_GetCalibratedResult(u8 *p0) {
    if ((*(u16 *)((u8 *)((u8 *)&sWork_tp) + 0x38) & 1) != 0) {
        return 1;
    }
    *(u16 *)p0 = *(u16 *)((u8 *)((u8 *)&sWork_tp) + 0x8);
    *(u16 *)((u8 *)p0 + 0x2) = *(u16 *)((u8 *)((u8 *)&sWork_tp) + 0xa);
    s32 t0 = *(u16 *)((u8 *)((u8 *)&sWork_tp) + 0xc);
    *(u16 *)((u8 *)p0 + 0x4) = t0;
    *(u16 *)((u8 *)p0 + 0x6) = *(u16 *)((u8 *)((u8 *)&sWork_tp) + 0xe);
    ((s32 (*)())TP_GetCalibratedPoint)(p0, p0, t0);
    return 0;
}

#pragma thumb reset

/* touch-panel sample */

/* touch-panel state at sWork_tp */

#pragma thumb on
static inline BOOL Start_020d9e90(u16 vcount, u8 freq) {
    if (PXI_SendWordByFifo(6, 0x02000100 | freq, 0) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(6, 0x01010000 | vcount, 0) < 0) {
        return FALSE;
    }
    return TRUE;
}

void TP_RequestAutoSamplingStartAsync(u16 vcount, u16 freq, TPData *buf, u16 n) {
    u8 ok;
    u32 e;
    u32 i;

    sWork_tp.samplingBufs = buf;
    sWork_tp.index = 0;
    sWork_tp.frequency = freq;
    sWork_tp.bufSize = n;
    for (i = 0; i < n; i++) {
        sWork_tp.samplingBufs[i].touch = 0;
    }
    e = OS_DisableInterrupts();
    ok = Start_020d9e90(vcount, (u8)freq);
    if (!ok) {
        OS_RestoreInterrupts(e);
        sWork_tp.errorFlags |= 2;
        if (sWork_tp.callback != NULL) {
            sWork_tp.callback(1, 4, 0);
        }
        return;
    }
    sWork_tp.busyFlags |= 2;
    sWork_tp.errorFlags &= (u16)~2;
    OS_RestoreInterrupts(e);
}
#pragma thumb reset

/* touch-panel sample */

/* touch-panel state at sWork_tp */

#pragma thumb on
void TP_RequestAutoSamplingStopAsync(void) {
    u32 e = OS_DisableInterrupts();
    BOOL ok = FALSE;

    if (PXI_SendWordByFifo(6, 0x03000200, 0) >= 0) {
        ok = TRUE;
    }
    if (!ok) {
        OS_RestoreInterrupts(e);
        sWork_tp.errorFlags |= 4;
        if (sWork_tp.callback != NULL) {
            sWork_tp.callback(2, 4, 0);
        }
        return;
    }
    sWork_tp.busyFlags |= 4;
    sWork_tp.errorFlags &= (u16)~4;
    OS_RestoreInterrupts(e);
}

s32 TP_GetLatestIndexInAuto(void) {
    return *(u16 *)((u8 *)((u8 *)&sWork_tp) + 0x10);
}

#pragma thumb reset

/* w14: ARM9 hardware divider access (registers 0x04000280..0x040002ac). */

#pragma thumb on

u32 TP_CalcCalibrateParam(TPCalibrateParam *cal, u16 rx1, u16 ry1, u16 dx1, u16 dy1, u16 rx2, u16 ry2, u16 dx2, u16 dy2) {
    s32 dy;
    u32 irq;
    s32 ry;
    s32 xDot;
    s32 yDot;
    s32 x0;
    s32 y0;

    if (rx1 >= 0x1000 || ry1 >= 0x1000 || rx2 >= 0x1000 || ry2 >= 0x1000) {
        return 1;
    }
    if (dx1 >= 0x100 || dx2 >= 0x100 || dy1 >= 0xc0 || dy2 >= 0xc0) {
        return 1;
    }
    if (dx1 == dx2 || dy1 == dy2 || rx1 == rx2 || ry1 == ry2) {
        return 1;
    }
    irq = OS_DisableInterrupts();
    HwDiv32_w14((rx1 - rx2) << 8, dx1 - dx2);
    ry = ry1 - ry2;
    dy = dy1 - dy2;
    xDot = HwDivResult32_w14();
    HwDiv32_w14(ry << 8, dy);
    if (xDot >= 0x8000 || xDot < -0x8000) {
        OS_RestoreInterrupts(irq);
        return 1;
    }
    cal->xDotSize = (s16)xDot;
    x0 = (s16)((((rx1 + rx2) << 8) - (dx1 + dx2) * cal->xDotSize) >> 7);
    if (x0 >= 0x8000 || x0 < -0x8000) {
        OS_RestoreInterrupts(irq);
        return 1;
    }
    cal->x0 = (s16)x0;
    yDot = HwDivResult32_w14();
    OS_RestoreInterrupts(irq);
    if (yDot >= 0x8000 || yDot < -0x8000) {
        return 1;
    }
    cal->yDotSize = (s16)yDot;
    y0 = (s16)((((ry1 + ry2) << 8) - (dy1 + dy2) * cal->yDotSize) >> 7);
    if (y0 >= 0x8000 || y0 < -0x8000) {
        return 1;
    }
    cal->y0 = (s16)y0;
    return 0;
}

#pragma thumb reset

/* touch-panel sample */

/* touch-panel state at sWork_tp */

#pragma thumb on
/* raw touch sample -> calibrated screen point, clamped to 256x192 */
void TP_GetCalibratedPoint(TPData *dst, const TPData *src) {
    const SNDCommand *c = (const SNDCommand *)&sWork_tp.calibrateParam;

    if (!sWork_tp.isCalibrated) {
        (*(s16 *)&dst->x) = src->x;
        (*(s16 *)&dst->y) = src->y;
        dst->touch = src->touch;
        dst->validity = src->validity;
        return;
    }
    dst->touch = src->touch;
    dst->validity = src->validity;
    if (!src->touch) {
        (*(s16 *)&dst->x) = 0;
        (*(s16 *)&dst->y) = 0;
        return;
    }
    (*(s16 *)&dst->x) = (s16)(((u64)((s64)(s32)(src->x << 2) - (s32)c->next) * (u64)(s64)(s32)c->arg[0]) >> 22);
    if ((s16)dst->x < 0) {
        (*(s16 *)&dst->x) = 0;
    } else if ((s16)dst->x > 0xff) {
        (*(s16 *)&dst->x) = 0xff;
    }
    (*(s16 *)&dst->y) = (s16)(((u64)((s64)(s32)(src->y << 2) - (s32)c->arg[1]) * (u64)(s64)(s32)c->arg[3]) >> 22);
    if ((s16)dst->y < 0) {
        (*(s16 *)&dst->y) = 0;
    } else if ((s16)dst->y > 0xbf) {
        (*(s16 *)&dst->y) = 0xbf;
    }
}
#pragma thumb reset

/* touch-panel sample */

/* touch-panel state at sWork_tp */

#pragma thumb on
void TP_WaitBusy(u32 mask) {
    while (*(volatile u16 *)&sWork_tp.busyFlags & mask) {
    }
}
#pragma thumb reset

/* touch-panel sample */

/* touch-panel state at sWork_tp */

#pragma thumb on
void TP_WaitAllBusy(void) {
    while (*(volatile u16 *)&sWork_tp.busyFlags != 0) {
    }
}

s32 TP_CheckBusy(s32 p0) {
    return ((s32)p0 & *(u16 *)((u8 *)((u8 *)&sWork_tp) + 0x3a));
}

s32 TP_CheckError(s32 p0) {
    return ((s32)p0 & *(u16 *)((u8 *)((u8 *)&sWork_tp) + 0x38));
}

#pragma thumb reset

