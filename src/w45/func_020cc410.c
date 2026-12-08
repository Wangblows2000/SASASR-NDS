#include <nitro/types.h>

#pragma thumb on

BOOL func_020cb064(void *arc);
BOOL func_020cc470(void *arc);
void func_020cb0d4(void *arc);

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkc;
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1c;
} UnkStruct_020cc410_sub;

typedef struct {
    u8 pad[0x14];
    u32 flags;
    u8 pad18[8];
    UnkStruct_020cc410_sub *sub;
} UnkStruct_020cc410;

static inline BOOL IsLoaded(UnkStruct_020cc410 *arc) {
    return (BOOL)((arc->flags & 2) != 0);
}

u32 func_020cc410(UnkStruct_020cc410 *arc) {
    u32 r = 0;
    if (IsLoaded(arc)) {
        UnkStruct_020cc410_sub *p = arc->sub;
        BOOL suspended = func_020cb064(arc);
        if (func_020cc470(arc)) {
            arc->flags &= ~4;
            r = p->unk1c;
            p->unk4 = p->unk14;
            p->unkc = p->unk18;
            p->unk1c = 0;
        }
        if (suspended) {
            func_020cb0d4(arc);
        }
    }
    return r;
}

#pragma thumb reset
