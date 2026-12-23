#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 a;
    u32 b;
} UnkPair_020b2864;

typedef struct {
    u8 pad[0x18];
    u32 f18;
} UnkStruct_020b2864;

extern char data_021135e0[];
u32 SBRefStr(s32 a, u32 b);
void TableEnter(u32 h, UnkPair_020b2864 *p);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);

void SBServerAddKeyValue(UnkStruct_020b2864 *c, u32 a, u32 b) {
    UnkPair_020b2864 pr;
    pr.a = SBRefStr(0, a);
    pr.b = SBRefStr(0, b);
    TableEnter(c->f18, &pr);
    gsDebugFormat(4, 4, 0x10, data_021135e0, a, b);
}

#pragma thumb reset
