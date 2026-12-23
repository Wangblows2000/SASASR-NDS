#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x38];
    s32 f38[2];
    u8 pad40[4];
    u8 f44[2];
    u8 pad46[6];
    s32 f4c;
} UnkSub_0203d634;

typedef struct {
    s32 a;
    s32 b;
} UnkPair_0203d634;

typedef struct {
    u8 pad0[4];
    UnkSub_0203d634 *f4;
    u8 pad8[4];
    u32 fc;
    u8 pad10[4];
    UnkPair_0203d634 f14[2];
    u8 f24[2];
} UnkStruct_0203d634;

void BgVram_FreeChar(int, s32);
void BgVram_FreeScreen(int, s32);

void BgScreen_UnloadVram(UnkStruct_0203d634 *p) {
    UnkSub_0203d634 *s;
    if (p->f4->f4c == 1) {
        if ((p->fc & 1) && p->f24[0] == 1) {
            BgVram_FreeChar(1, p->f14[0].a);
            BgVram_FreeScreen(1, p->f14[0].b);
            p->f4->f44[0] = 0;
            p->f4->f38[0] = 0;
            p->f24[0] = 0;
        }
        if ((p->fc & 2) && p->f24[1] == 1) {
            BgVram_FreeChar(2, p->f14[1].a);
            BgVram_FreeScreen(2, p->f14[1].b);
            p->f4->f44[1] = 0;
            p->f4->f38[1] = 0;
            p->f24[1] = 0;
        }
    }
    s = p->f4;
    if (s->f4c != 0) {
        s->f4c--;
    }
}

#pragma thumb reset
