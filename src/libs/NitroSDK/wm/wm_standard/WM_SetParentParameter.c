#include <nitro/types.h>

typedef struct UnkParam_020debf4 {
    void *buf;      /* 0x00 */
    u16 bufSize;    /* 0x04 */
    u8 pad06[0x14 - 6];
    u16 f14;        /* 0x14 */
    u8 pad16[0x34 - 0x16];
    u16 f34;        /* 0x34 */
    u16 f36;        /* 0x36 */
} UnkParam_020debf4;

s32 WMi_CheckStateEx(u32 n, ...);
void WmCheckParentParameter(UnkParam_020debf4 *p);
void WMi_SetCallbackTable(u32 idx, u32 v);
void DC_StoreRange(void *p, u32 size);
s32 WMi_SendCommand(u16 cmd, u16 n, ...);

#pragma thumb on

s32 WM_SetParentParameter(u32 cb, UnkParam_020debf4 *p) {
    s32 r = WMi_CheckStateEx(1, 2);
    if (r != 0) {
        return r;
    }
    if (p == NULL) {
        return 6;
    }
    if (p->bufSize != 0 && p->buf == NULL) {
        return 6;
    }
    if (p->f34 + (p->f14 ? 0x2a : 0) > 0x200 || p->f36 + (p->f14 ? 6 : 0) > 0x200) {
        return 6;
    }
    WmCheckParentParameter(p);
    WMi_SetCallbackTable(7, cb);
    DC_StoreRange(p, 0x40);
    if (p->bufSize != 0) {
        DC_StoreRange(p->buf, p->bufSize);
    }
    r = WMi_SendCommand(7, 1, p);
    if (r == 0) {
        r = 2;
    }
    return r;
}

#pragma thumb reset
