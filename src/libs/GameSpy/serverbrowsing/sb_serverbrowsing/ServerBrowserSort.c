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

char *strcpy(char *dst, const char *src);
s32 SBServerListSort(void *p, u32 a, UnkArg_020b327c arg);

s32 ServerBrowserSort(UnkStruct_020b327c *m, u32 a, const char *s, u32 d) {
    UnkArg_020b327c arg;
    arg.d = d;
    strcpy(arg.s, s);
    return SBServerListSort(m->f4c, a, arg);
}

#pragma thumb reset
