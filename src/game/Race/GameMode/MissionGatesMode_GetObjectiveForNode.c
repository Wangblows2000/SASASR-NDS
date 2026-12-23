#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x1a];
    u16 pad1a_lo : 13;
    u16 type : 3;
    u8 pad1c[4];
} UnkInfo_02022270;

typedef struct {
    UnkInfo_02022270 *base;
} UnkTable_02022270;

typedef struct {
    u8 pad0[0x220];
    s32 f220;
    s32 f224;
} UnkStruct_02022270;

extern u8 *gTrack;

s32 MissionGatesMode_GetObjectiveForNode(UnkStruct_02022270 *p, s32 idx) {
    s32 r = 0;
    u32 type = (*(UnkTable_02022270 **)(gTrack + 0x2658))->base[idx].type;
    if (type == 3) {
        r = 1;
    } else if (type == 1) {
        r = 2;
    } else if (type == 2) {
        r = 3;
    } else if (type == 4) {
        s32 m = (p->f224 + p->f220 * idx) % 3;
        if (m == 0) {
            r = 1;
        } else if (m == 1) {
            r = 2;
        } else {
            r = 3;
        }
    } else if (type == 5) {
        r = 4;
    }
    return r;
}

#pragma thumb reset
