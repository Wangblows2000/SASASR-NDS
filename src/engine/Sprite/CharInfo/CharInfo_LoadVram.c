#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padc[4];
    s32 f10;
} UnkRes_0203e894;

typedef struct {
    u8 pad0[0x10];
    UnkRes_0203e894 *f10;
    u8 f14[0x24];
    s32 f38[2];
    u32 f40;
    u8 f44[2];
    u8 pad46[6];
    s32 f4c;
} UnkStruct_0203e894;

s32 ObjVram_Alloc(int, s32);
void NNS_G2dLoadImage2DMapping(UnkRes_0203e894 *, s32, int, void *);
void NNS_G2dLoadImage1DMapping(UnkRes_0203e894 *, s32, int, void *);

void CharInfo_LoadVram(UnkStruct_0203e894 *p) {
    s32 r;
    if (p->f4c == 0) {
        if (p->f44[0] == 0 && (p->f40 & 1)) {
            r = ObjVram_Alloc(1, p->f10->f10);
            p->f38[0] = r;
            if (r != 0x1000000) {
                if (p->f10->f8 == 0) {
                    NNS_G2dLoadImage2DMapping(p->f10, r, 1, p->f14);
                } else {
                    NNS_G2dLoadImage1DMapping(p->f10, r, 1, p->f14);
                }
            }
            p->f44[0] = 1;
        }
        if (p->f44[1] == 0 && (p->f40 & 2)) {
            r = ObjVram_Alloc(2, p->f10->f10);
            p->f38[1] = r;
            if (r != 0x1000000) {
                if (p->f10->f8 == 0) {
                    NNS_G2dLoadImage2DMapping(p->f10, r, 2, p->f14);
                } else {
                    NNS_G2dLoadImage1DMapping(p->f10, r, 2, p->f14);
                }
            }
            p->f44[1] = 1;
        }
    }
    p->f4c++;
}

#pragma thumb reset
