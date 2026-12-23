#include <nitro/types.h>
#include <w68/dwc68.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 kind;
    u16 f4;
    u16 f6;
    u16 code;
    u16 fa;
    u16 fc;
    u16 count;
    u32 f10[16];
    u16 f50[16];
} UnkEv_020b6488;

W68Ctx *WCMi_GetSystemWork(void);
void WcmSetPhase(int s);
void WcmNotify(int err, void *p, int code, int line);
void WcmNotifyEx(u16 a, u16 b, u32 c, u32 d, u32 e);
void WcmWmReset(void);
void DC_InvalidateRange(void *p, u32 n);
void DC_StoreRange(void *p, u32 n);
void WCMi_EntryApList(u32 a, u16 id);
s32 MATH_CountPopulation(u32 x);
u32 MATH_CountLeadingZerosFunc(u32 x);
u16 WcmGetNextScanChannel(int x);
int WM_StartScanEx(void (*cb)(void *), void *arg);
int WM_EndScan(void (*cb)(void *));
void WcmWmcbEndScan(void *e);

void WcmWmcbScanEx(UnkEv_020b6488 *e) {
    W68Ctx *c;
    int r = 0x14;
    int i;
    u32 n;
    u32 t;

    c = WCMi_GetSystemWork();
    switch (e->kind) {
    case 0:
        if (c->state == 5) {
            WcmSetPhase(6);
            WcmNotify(0, NULL, 0, 0x346);
        }
        switch (c->state) {
        case 6:
            c->f12da = 7;
            if (e->code == 5) {
                DC_InvalidateRange(c->f22a0, c->f22a4);
                for (i = 0; i < e->count; i++) {
                    WCMi_EntryApList(e->f10[i], e->f50[i]);
                    WcmNotifyEx(7, 0, e->f10[i], (u32)e, 0x35c);
                }
            }
            if ((c->f12d4 & 0xc00000) == 0xc00000) {
                n = MATH_CountPopulation(c->f12d4 & 0x3ffe);
                if (n != 0) {
                    t = c->f22e4;
                    if (t % n == 0) {
                        WcmNotifyEx(8, 0, t, 0, 0x36a);
                    }
                }
            }
            c->f22a6 = (1 << WcmGetNextScanChannel((u16)(0x20 - MATH_CountLeadingZerosFunc(e->fa)))) >> 1;
            DC_StoreRange(c->f22a0, c->f22a4);
            c->f22e4++;
            r = WM_StartScanEx((void (*)(void *))WcmWmcbScanEx, &c->f22a0);
            break;
        case 7:
            r = WM_EndScan(WcmWmcbEndScan);
            break;
        case 0xd:
            WcmWmReset();
            return;
        }
        switch (r) {
        case 2:
            break;
        case 8:
            WcmSetPhase(0xc);
            WcmNotify(1, NULL, 0, 0x395);
            return;
        case 3:
        default:
            WcmSetPhase(0xb);
            WcmNotify(7, NULL, 0, 0x39e);
            return;
        }
        break;
    case 1:
        WcmWmReset();
        return;
    case 2:
    case 3:
    case 4:
    default:
        WcmSetPhase(0xb);
        WcmNotify(7, NULL, 0, 0x3af);
        break;
    }
}

#pragma thumb reset
