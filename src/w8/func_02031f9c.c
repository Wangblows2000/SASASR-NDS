#include <nitro/types.h>

typedef struct {
    s32 a, b, c, d, e;
    s32 f, g;
    s32 arr[12];
} UnkCfg_02031f9c;

typedef struct {
    u8 pad0[0x834];
    s32 f834;
    u8 pad838[0xba0 - 0x838];
    s32 fba0;
    u8 fba4;
} UnkRacer_02031f9c;

typedef struct {
    u8 pad0[0x7ac];
    u32 f7ac;
} UnkStruct_02031f9c;

extern void *data_027e018c;

BOOL func_02042fb8(void *);
void func_0202cdf0(UnkRacer_02031f9c *, UnkCfg_02031f9c *);
void func_020d5208(const void *, void *, u32);
void func_020431e4(void *, void *, s32, s32);
void *func_02043154(void *);
void func_02042714(void *, s32);

#pragma thumb on
void func_02031f9c(UnkStruct_02031f9c *o, UnkRacer_02031f9c *r)
{
    UnkCfg_02031f9c c;
    u8 buf[0x50];
    if (r->fba4 == 0 && r->f834 == 0 && func_02042fb8(data_027e018c)) {
        func_0202cdf0(r, &c);
        buf[0] = 8;
        buf[1] = r->fba0;
        func_020d5208(&c, &buf[2], sizeof(c));
        func_020431e4(data_027e018c, buf, 0x4e, -1);
        func_02042714(func_02043154(data_027e018c), 10);
        r->fba4 = 1;
        o->f7ac |= 1 << r->fba0;
    }
}
#pragma thumb reset
