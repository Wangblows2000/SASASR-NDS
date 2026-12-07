#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 v;
} UnkKey_0203e820;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
} UnkRes_0203e820;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    UnkRes_0203e820 *f10;
    u8 f14[0x24];
    s32 f38;
    s32 f3c;
    s32 f40;
    u8 f44;
    u8 f45;
    u8 pad46[2];
    UnkKey_0203e820 f48;
    s32 f4c;
} UnkStruct_0203e820;

BOOL func_020c1360(void *, u32);
void func_020c1af0(void *);
void func_020c1280(void *, UnkRes_0203e820 **);
void func_020c12b0(void *, UnkRes_0203e820 **);
void func_020d752c(s32, s32);

UnkStruct_0203e820 *func_0203e820(UnkStruct_0203e820 *p, void *b, s32 c, UnkKey_0203e820 k) {
    p->f0 = 0;
    p->f4 = 0;
    p->f8 = 0;
    p->fc = 0;
    p->f10 = NULL;
    p->f38 = 0x1000000;
    p->f3c = 0x1000000;
    p->f40 = c;
    p->f44 = 0;
    p->f45 = 0;
    p->f48 = k;
    p->f4c = 0;
    if (func_020c1360(b, 0x43504f53) == 0) {
        func_020c1af0(p->f14);
        func_020c1280(b, &p->f10);
    } else {
        func_020c12b0(b, &p->f10);
    }
    func_020d752c(p->f10->f14, p->f10->f10);
    return p;
}

#pragma thumb reset
