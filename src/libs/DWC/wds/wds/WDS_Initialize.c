#include <nitro/types.h>
typedef struct {
    u8 pad0[0x1a90];
    s32 state;
    u16 f1a94;
    u8 f1a96[2];
} UnkWork_0206dfc8;
extern UnkWork_0206dfc8 *sWork_wds;
u32 WDS_GetWorkAreaSize(void);
void MI_CpuFill8(void *dst, s32 c, u32 n);
void MATHi_CRC16InitTableRev(void *p, u32 poly);
s32 WM_Initialize(UnkWork_0206dfc8 *w, void *cb, void *arg);
#pragma thumb on
s32 WDS_Initialize(UnkWork_0206dfc8 *w, void *cb, void *arg) {
    s32 r;
    if (cb == NULL) {
        return -1;
    }
    sWork_wds = w;
    MI_CpuFill8(sWork_wds, 0, WDS_GetWorkAreaSize());
    sWork_wds->state = 0;
    sWork_wds->f1a94 = 0;
    MATHi_CRC16InitTableRev(sWork_wds->f1a96, 0xa001);
    r = WM_Initialize(sWork_wds, cb, arg);
    if (r == 2) {
        r = 0;
    }
    return r;
}
#pragma thumb reset
