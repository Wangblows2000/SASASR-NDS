#include <nitro/types.h>
typedef struct {
    u8 pad0[0x1a88];
    s32 count;
    u32 pad1a8c;
    s32 state;
} UnkWork_0206e170;
typedef struct {
    u32 f0;
    u8 d[0x74];
} UnkOut_0206e170;
extern UnkWork_0206e170 *sWork_wds;
void MI_CpuFill8(void *dst, s32 c, u32 n);
s32 WDS_GetApInfoByIndex(s32 idx, UnkOut_0206e170 *out);
#pragma thumb on
s32 WDS_GetApInfoAll(UnkOut_0206e170 *out) {
    s32 i;
    if (sWork_wds->state != 2) {
        return -1;
    }
    MI_CpuFill8(out, 0, 0x780);
    for (i = 0; i < 16; i++) {
        out[i].f0 = 0;
    }
    for (i = 0; i < sWork_wds->count; i++) {
        if (WDS_GetApInfoByIndex(i, &out[i]) == -1) {
            break;
        }
    }
    return 0;
}
#pragma thumb reset
