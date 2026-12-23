#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

typedef void (*Cb_020d3150)(s32 type, void *arg);

typedef struct {
    u16 apiid;      /* 0x00 */
    u16 errcode;    /* 0x02 */
    u16 f4;         /* 0x04 */
    u16 f6;
    u16 f8;         /* 0x08 */
    u16 fa;         /* 0x0a */
    u16 fc;
    u16 fe;
    u16 f10;        /* 0x10 */
} Arg_020d3150;

typedef struct {
    u8 pad0[0x14e8];
    s32 f14e8[15];
} X_020d3150;

typedef struct {
    u8 pad0[0x4];
    u32 f4;
} Arg32_020d3150;

extern u8 sWmParam_mb_wm[];

#define WK (sWork_mb_wm.work)
#define WK2 (*(u8 * volatile *)&sWork_mb_wm.work)
#define WU16(o) (*(u16 *)(WK + (o)))
#define WCB (*(Cb_020d3150 *)(WK + 0x51c))
#define XS32(o) (*(s32 *)(sWork_mb_wm.p10 + (o)))

void MBi_StartParentSetup(void);
void MBi_CommEnd(Arg_020d3150 *arg);
BOOL MBi_IsSendEnabled(void);
void MBi_CheckWmErrcode(s32 kind, s32 res);
s32 WM_SetParentParameter(void (*cb)(Arg_020d3150 *), u8 *w);
s32 WM_SetBeaconIndication(void (*cb)(Arg_020d3150 *), s32 v);
s32 WMi_StartParentEx(void (*cb)(Arg_020d3150 *), u32 v);
s32 WM_StartMPEx(void (*cb)(Arg_020d3150 *), u32 a, u16 b, u8 *c, u16 d, u16 e, s32 f, s32 g, s32 h, s32 i, s32 j);
s32 WM_End(void (*cb)(Arg_020d3150 *));
void WM_SetPortCallback(s32 a, s32 b, s32 c);
void WM_SetIndCallback(s32 a);
void OS_SpinWaitSysCycles(u32 v);
void OS_Terminate(void);

static inline BOOL Busy_020d3150(void) {
    return WU16(0x52c) != 0;
}

void MBi_ParentCallback(Arg_020d3150 *arg) {
    switch (arg->apiid) {
    case 0:
        if (arg->errcode != 0) {
            WCB(0x100, arg);
        } else {
            MBi_StartParentSetup();
        }
        break;
    case 0x1d:
        if (arg->errcode != 0) {
            WCB(0x100, arg);
        } else {
            MBi_CheckWmErrcode(7, WM_SetParentParameter(MBi_ParentCallback, WK));
        }
        break;
    case 7:
        WCB(0x15, arg);
        MBi_CheckWmErrcode(0x19, WM_SetBeaconIndication(MBi_ParentCallback, 1));
        break;
    case 0x19:
        if (WU16(0x526) == 0) {
            if (arg->errcode != 0) {
                WCB(0x100, arg);
            } else {
                MBi_CheckWmErrcode(8, WMi_StartParentEx(MBi_ParentCallback, *(u32 *)(sWmParam_mb_wm + 8)));
            }
        } else {
            if (arg->errcode != 0) {
                WU16(0x526) = 0;
                WCB(0x100, arg);
            } else {
                MBi_CommEnd(arg);
            }
        }
        break;
    case 8:
        if (arg->errcode != 0) {
            WCB(0x100, arg);
            break;
        }
        switch (arg->f8) {
        case 0:
            WU16(0x52a) = 0;
            WU16(0x528) = 0;
            break;
        case 7:
            if (WU16(0x526) == 1)
                break;
            WU16(0x52a) |= (u16)(1 << arg->f10);
            WCB(0, arg);
            if (WU16(0x528) == 0 && XS32(0x131c) == 0) {
                u32 flag;
                u8 *w;
                XS32(0x131c) = 1;
                flag = 1;
                if (WU16(0x52c) != 0)
                    flag = 0;
                w = WK2;
                MBi_CheckWmErrcode(0xe, WM_StartMPEx(MBi_ParentCallback, *(u32 *)(w + 0x504), *(u16 *)(w + 0x51a), w + 0x40,
                                                 *(u16 *)(w + 0x518), (u16)flag, 0, 0, 0, 1, 1));
            } else if (MBi_IsSendEnabled()) {
                WCB(0x19, NULL);
            }
            break;
        case 9:
            WU16(0x52a) &= (u16)~(1 << arg->f10);
            WCB(1, arg);
            break;
        case 2:
            if (WU16(0x526) == 1)
                break;
            WCB(0x1c, arg);
            break;
        case 0x1a:
            break;
        default:
            WCB(0x100, arg);
            break;
        }
        break;
    case 0xe:
        XS32(0x131c) = 0;
        switch (arg->f4) {
        case 0xa:
            WU16(0x528) = 1;
            if (WU16(0x526) == 0)
                WCB(0x19, NULL);
            break;
        case 0xb:
            WCB(3, (void *)((Arg32_020d3150 *)((u8 *)arg + 4))->f4);
            break;
        default:
            WCB(0x100, arg);
            break;
        }
        break;
    case 0xf:
        if (XS32(0x74c8) != 0) {
            u32 i;
            u32 n = 0;
            for (i = 0; i < 15; i++) {
                if (((X_020d3150 *)sWork_mb_wm.p10)->f14e8[i] != 0) {
                    n++;
                    if (n >= 2)
                        break;
                }
            }
            if (n == 1)
                OS_SpinWaitSysCycles(0x1964);
        }
        WK[0x50c] = 0;
        if (arg->errcode == 0) {
            WCB(2, arg);
            if (WU16(0x526) == 0)
                WCB(0x19, NULL);
        } else if (arg->errcode == 0xa) {
            WCB(0x2a, arg);
        } else {
            WCB(0x13, arg);
            if (WU16(0x526) == 0)
                WCB(0x19, NULL);
        }
        break;
    case 1:
        if (XS32(0x1320) == 0) {
            if (arg->errcode != 0) {
                WU16(0x526) = 0;
                WCB(0x100, arg);
            } else {
                WU16(0x52a) = 0;
                WU16(0x528) = 0;
                MBi_CheckWmErrcode(2, WM_End(MBi_ParentCallback));
            }
        } else {
            WM_SetPortCallback(1, 0, 0);
            WM_SetIndCallback(0);
            if (arg->errcode != 0) {
                WU16(0x526) = 0;
                WCB(0x100, arg);
            } else {
                MBi_CheckWmErrcode(0x19, WM_SetBeaconIndication(MBi_ParentCallback, 0));
            }
        }
        break;
    case 2:
        if (arg->errcode != 0) {
            WU16(0x526) = 0;
            WCB(0x100, arg);
        } else {
            MBi_CommEnd(arg);
        }
        break;
    case 0xd:
        if (arg->errcode == 0)
            WU16(0x52a) &= (u16)~arg->fa;
        break;
    case 0x80:
        switch (arg->f4) {
        case 0x10:
            WCB(0x1d, arg);
            break;
        case 0x11:
            WCB(0x1f, arg);
            break;
        case 0x12:
            WCB(0x20, arg);
            break;
        case 0x13:
            WCB(0x21, arg);
            break;
        case 0x14:
            break;
        case 0x15:
            break;
        case 0x16:
            OS_Terminate();
            break;
        case 0x17:
            break;
        }
        break;
    default:
        WCB(0x100, arg);
        break;
    }
}

#pragma thumb reset
