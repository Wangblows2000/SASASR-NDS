#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char s[0x100];
    u32 d;
} UnkArg_020b327c;

typedef struct {
    u8 pad[0x4c];
    u8 f4c[4];
} UnkStruct_020b327c;

char *func_020e37a0(char *dst, const char *src);
s32 func_020b3584(void *p, u32 a, UnkArg_020b327c arg);

s32 func_020b327c(UnkStruct_020b327c *m, u32 a, const char *s, u32 d) {
    UnkArg_020b327c arg;
    func_020e37a0(arg.s, s);
    arg.d = d;
    return func_020b3584(m->f4c, a, arg);
}

#pragma thumb reset
