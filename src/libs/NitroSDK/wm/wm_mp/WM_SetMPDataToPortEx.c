#include <nitro/types.h>

typedef struct {
    u8 _0[0x7c];
    u16 *sendBuf;    /* 0x7c */
    u8 _80[0x86 - 0x80];
    u16 f86;         /* 0x86 */
    u8 _88[0x182 - 0x88];
    u16 f182;        /* 0x182 */
    u8 _184[0x188 - 0x184];
    u16 f188;        /* 0x188 */
} UnkWork_020df19c;

typedef struct {
    u32 _0;
    UnkWork_020df19c *work;
} UnkCtx_020df19c;

UnkCtx_020df19c *WMi_GetSystemWork(void);
s32 WMi_CheckStateEx(u32 n, u32 a, u32 b);
void DC_InvalidateRange(void *p, u32 size);
void DC_StoreRange(void *p, u32 size);
s32 WMi_SendCommand(u32 cmd, u32 n, ...);

#pragma thumb on
s32 WM_SetMPDataToPortEx(void *cb, void *arg, u16 *data, u16 size, u16 a, u16 b, u16 c) {
    u32 ok = 1;
    UnkWork_020df19c *w = WMi_GetSystemWork()->work;
    s32 r;

    r = WMi_CheckStateEx(2, 9, 10);
    if (r != 0) {
        return r;
    }
    DC_InvalidateRange(&w->f188, 2);
    if (w->f188 == 0) {
        DC_InvalidateRange(&w->f182, 2);
        ok = w->f182;
        DC_InvalidateRange(&w->f86, 2);
    }
    if (data == NULL) {
        return 6;
    }
    if (ok == 0) {
        return 7;
    }
    DC_InvalidateRange(&w->sendBuf, 2);
    if (data == w->sendBuf) {
        return 6;
    }
    if (size > 0x200) {
        return 6;
    }
    if (size == 0) {
        return 6;
    }
    DC_StoreRange(data, size);
    r = WMi_SendCommand(0xf, 7, data, size, a, b, c, cb, arg);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
