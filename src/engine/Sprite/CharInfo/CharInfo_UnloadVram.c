#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x18];
    s32 f18[2];
    u8 pad20[0x18];
    s32 f38[2];
    u32 f40;
    u8 f44[2];
    u8 pad46[6];
    s32 f4c;
} UnkStruct_0203e940;

void ObjVram_Free(int, s32);

void CharInfo_UnloadVram(UnkStruct_0203e940 *p) {
    if (p->f4c == 1) {
        if ((p->f40 & 1) && p->f44[0] == 1) {
            ObjVram_Free(1, p->f38[0]);
            p->f18[0] = -1;
            p->f44[0] = 0;
        }
        if ((p->f40 & 2) && p->f44[1] == 1) {
            ObjVram_Free(2, p->f38[1]);
            p->f18[1] = -1;
            p->f44[1] = 0;
        }
    }
    if (p->f4c != 0) {
        p->f4c--;
    }
}

#pragma thumb reset
