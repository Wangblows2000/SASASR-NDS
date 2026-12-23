#include <nitro/types.h>
typedef struct {
    u8 d[0x70];
} UnkEnt_0206e104;
typedef struct {
    u8 pad0[0x1348];
    UnkEnt_0206e104 ent[16];
    u16 link[16];
    u8 pad1a68[0x20];
    s32 count;
    u32 pad1a8c;
    s32 state;
} UnkWork_0206e104;
typedef struct {
    u32 f0;
    u16 link;
    u8 d[0x70];
} UnkOut_0206e104;
extern UnkWork_0206e104 *sWork_wds;
void MI_CpuFill8(void *dst, s32 c, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
#pragma thumb on
s32 WDS_GetApInfoByIndex(s32 idx, UnkOut_0206e104 *out) {
    if (sWork_wds->state != 2) {
        return -1;
    }
    if (idx < 0 || idx >= sWork_wds->count) {
        return -1;
    }
    MI_CpuFill8(out, 0, 0x78);
    out->f0 = 1;
    out->link = sWork_wds->link[idx];
    MI_CpuCopy8(&sWork_wds->ent[idx], out->d, 0x70);
    return 0;
}
#pragma thumb reset
