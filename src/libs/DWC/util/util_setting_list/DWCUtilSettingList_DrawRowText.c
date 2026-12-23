#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x40];
    u8 f40[0xc0 - 0x40];
    u8 fc0[4];
    u8 fc4[4];
    u8 fc8[4];
    u8 fcc[4];
    u8 pad_d0[0xe6 - 0xd0];
    u8 fe6_lo : 2;
    u8 fe6_hi : 6;
    u8 pad_e7[0xf0 - 0xe7];
    u8 ff0[4];
    u8 pad_f4;
    u8 ff5;
    u8 ff6;
} UnkCtx_02084914;

UnkCtx_02084914 *DWCUtilConfig_GetEdited(void);
void DWCUtilSettingList_DrawText(void *s, s32 b);
void DWCUtilSettingList_DrawAddress(void *s, s32 b);
void MI_CpuFill8(void *dst, s32 v, u32 n);
void memset(void *dst, int v, u32 n);

void DWCUtilSettingList_DrawRowText(s32 a, s32 b) {
    UnkCtx_02084914 *p = DWCUtilConfig_GetEdited();
    s32 n;
    char buf[0x21];

    switch (a) {
    case 0:
        DWCUtilSettingList_DrawText(p->f40, b);
        return;
    case 1:
        switch (p->fe6_lo) {
        case 0:
            return;
        case 1:
            n = 0xa;
            break;
        case 2:
            n = 0x1a;
            break;
        case 3:
            n = 0x20;
            break;
        }
        if (p->fe6_hi == 1) {
            n /= 2;
        }
        MI_CpuFill8(buf, 0, 0x21);
        memset(buf, 0x2a, n);
        DWCUtilSettingList_DrawText(buf, b);
        return;
    case 3:
        if (p->ff5 == 0) {
            DWCUtilSettingList_DrawAddress(p->fc0, b);
        }
        return;
    case 4:
        if (p->ff5 == 0) {
            DWCUtilSettingList_DrawAddress(p->ff0, b);
        }
        return;
    case 5:
        if (p->ff5 == 0) {
            DWCUtilSettingList_DrawAddress(p->fc4, b);
        }
        return;
    case 7:
        if (p->ff6 == 0) {
            DWCUtilSettingList_DrawAddress(p->fc8, b);
        }
        return;
    case 8:
        if (p->ff6 == 0) {
            DWCUtilSettingList_DrawAddress(p->fcc, b);
        }
        return;
    }
}

#pragma thumb reset
