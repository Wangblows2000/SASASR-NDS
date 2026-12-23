#include <nitro/types.h>

#pragma thumb on

typedef struct UnkP_020d404c {
    u8 pad0[0x32];
    u16 f32;          /* 0x032 */
    u16 f34;          /* 0x034 */
    u16 f36;          /* 0x036 */
    u8 pad38[0x500 - 0x38];
    u16 f500;         /* 0x500 */
    u16 f502;         /* 0x502 */
    u8 pad504[4];
    void *f508;       /* 0x508 */
    u8 pad50c[0x518 - 0x50c];
    u16 f518;         /* 0x518 */
    u16 f51a;         /* 0x51a */
    void *f51c;       /* 0x51c */
    u8 pad520[4];
    u16 f524;         /* 0x524 */
} UnkP_020d404c;

typedef struct UnkW_020d404c {
    u8 pad0[0x1318];
    u32 f1318;        /* 0x1318 */
    u8 pad131c[0x1340 - 0x131c];
    u8 f1340[0x14e4 - 0x1340];
    u32 f14e4;        /* 0x14e4 */
    u32 st[15];       /* 0x14e8 */
    u8 f1524;         /* 0x1524 */
    u8 f1525;
    s8 grp[15];       /* 0x1526 */
    u8 pad1535[0x1538 - 0x1535];
    u8 f1538[0x1754 - 0x1538];
    u8 f1754[0x1788 - 0x1754];
    u8 f1788[0x74c8 - 0x1788];
    u32 f74c8;        /* 0x74c8 */
} UnkW_020d404c;

typedef struct UnkCtx_020d404c {
    u32 f0;
    u32 f4;
    u32 f8;
    UnkP_020d404c *p;   /* 0x0c */
    UnkW_020d404c *w;   /* 0x10 */
} UnkCtx_020d404c;

extern UnkCtx_020d404c sWork_mb_wm;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 old);
void MIi_CpuClear16(u32 val, void *dst, u32 len);
void MI_CpuFill8(void *dst, u32 val, u32 len);
void MB_CommSetParentStateCallback(u32 x);
void MBi_SetChildMPMaxSize(u16 x);
void MBi_SetParentPieceBuffer(void *p);
void MBi_CommParentCallback(void);
void MBi_ParentCallback(void);
void MB_InitSendGameInfoStatus(void);
int MBi_StartCommon(void);
u32 PXI_IsCallbackReady(u32 a, u32 b);

int MB_StartParentCore(u16 a0) {
    u32 x;
    u32 en;
    int i;
    int r;

    en = OS_DisableInterrupts();
    sWork_mb_wm.p->f32 = a0;
    sWork_mb_wm.f4 = ((u32)sWork_mb_wm.w + 0x7d1f) & ~0x1f;
    x = sWork_mb_wm.w->f14e4;
    MIi_CpuClear16(0, sWork_mb_wm.w->f1340, 0x69c0);
    MB_CommSetParentStateCallback(x);
    sWork_mb_wm.w->f1318 = sWork_mb_wm.p->f500 - 6;
    MBi_SetChildMPMaxSize(sWork_mb_wm.p->f502);
    MBi_SetParentPieceBuffer(sWork_mb_wm.w->f1538);
    for (i = 0; i < 15; i++) {
        sWork_mb_wm.w->st[i] = 0;
        sWork_mb_wm.w->grp[i] = -1;
    }
    sWork_mb_wm.w->f1524 = 0;
    MIi_CpuClear16(0, sWork_mb_wm.w->f1788, 0x5d40);
    MI_CpuFill8(sWork_mb_wm.w->f1754, 0, 0x1e);
    sWork_mb_wm.p->f524 = 1;
    sWork_mb_wm.p->f51c = (void *)MBi_CommParentCallback;
    sWork_mb_wm.p->f508 = (void *)MBi_ParentCallback;
    sWork_mb_wm.p->f34 = sWork_mb_wm.p->f500;
    sWork_mb_wm.p->f518 = (sWork_mb_wm.p->f34 + 0x23) & ~0x1f;
    sWork_mb_wm.p->f36 = sWork_mb_wm.p->f502;
    sWork_mb_wm.p->f51a = (((sWork_mb_wm.p->f36 + 0xe) * 0xf + 0x29) & ~0x1f) * 2;
    MB_InitSendGameInfoStatus();
    r = MBi_StartCommon();
    OS_RestoreInterrupts(en);
    sWork_mb_wm.w->f74c8 = PXI_IsCallbackReady(0xf, 1);
    return r;
}

#pragma thumb reset
