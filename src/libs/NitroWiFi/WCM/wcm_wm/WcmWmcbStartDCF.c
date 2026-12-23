#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

typedef struct {
    u8 pad0[6];
    u16 f6;
    u8 pad8[0xe - 8];
    u16 fe;
    u8 pad10[0x18 - 0x10];
    u8 f18[6];
    u8 f1e[0x2c - 0x1e];
    u8 f2c[4];
} UnkBody_020b6894;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    UnkBody_020b6894 *f8;
} UnkMsg_020b6894;

W39Ctx *WCMi_GetSystemWork(void);
void WcmSetPhase(int s);
void WcmWmReset(void);
void WcmNotify(int a, void *b, int c, int d);
void WCMi_ShelterRssi(s32 x);
void DC_InvalidateRange(void *p, u32 n);
void WCMi_CpsifRecvCallback(void *a, void *b, void *c, u16 d);

void WcmWmcbStartDCF(UnkMsg_020b6894 *m) {
    W39Ctx *ctx = WCMi_GetSystemWork();
    switch (m->f2) {
    case 0:
        switch (m->f4) {
        case 0xe:
            if (ctx->state == 12) {
                WcmSetPhase(8);
                WcmWmReset();
                return;
            }
            WcmSetPhase(9);
            WcmNotify(0, ctx->f12e0, 0, 0x4b7);
            break;
        case 0xf:
            WCMi_ShelterRssi((u8)(m->f8->fe >> 8));
            DC_InvalidateRange(m->f8, 0x620);
            WCMi_CpsifRecvCallback(m->f8->f1e, m->f8->f18, m->f8->f2c, m->f8->f6);
            break;
        default:
            WcmSetPhase(11);
            WcmNotify(7, ctx->f12e0, m->f4, 0x4c6);
            break;
        }
        break;
    case 4:
    default:
        WcmSetPhase(11);
        WcmNotify(7, ctx->f12e0, 0, 0x4d1);
        break;
    }
}

#pragma thumb reset
