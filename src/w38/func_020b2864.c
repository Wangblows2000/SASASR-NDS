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
u32 func_020b37ec(s32 a, u32 b);
void func_0209b1b0(u32 h, UnkPair_020b2864 *p);
void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);

void func_020b2864(UnkStruct_020b2864 *c, u32 a, u32 b) {
    UnkPair_020b2864 pr;
    pr.a = func_020b37ec(0, a);
    pr.b = func_020b37ec(0, b);
    func_0209b1b0(c->f18, &pr);
    func_0209c578(4, 4, 0x10, data_021135e0, a, b);
}

#pragma thumb reset
