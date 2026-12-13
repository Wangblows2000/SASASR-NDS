#include <nitro/types.h>

typedef struct UnkSub_020ddba4 {
    u32 f0;
    u8 *buf;    /* 0x4 */
} UnkSub_020ddba4;

typedef struct UnkStruct_020ddba4 {
    u8 pad000[0xc];
    u32 active : 1; /* 0x00c */
    u32 rest : 31;
    u8 pad010[0xa30 - 0x10];
    UnkSub_020ddba4 sub; /* 0xa30 */
} UnkStruct_020ddba4;

UnkStruct_020ddba4 *func_020cc460(u32 id);
void func_020d5208(const void *src, void *dst, u32 n);

#pragma thumb on

static inline UnkSub_020ddba4 *GetSub_020ddba4(UnkStruct_020ddba4 *o) {
    return o->active ? &o->sub : NULL;
}

s32 func_020ddba4(u32 id, void *dst, u32 off, u32 n) {
    s32 ret = 5;
    UnkSub_020ddba4 *s = GetSub_020ddba4(func_020cc460(id));
    if (s != NULL) {
        func_020d5208(s->buf + off, dst, n);
        ret = 0;
    }
    return ret;
}

#pragma thumb reset
