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

UnkStruct_020ddba4 *FS_GetArchiveBase(u32 id);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

#pragma thumb on

static inline UnkSub_020ddba4 *GetSub_020ddba4(UnkStruct_020ddba4 *o) {
    return o->active ? &o->sub : NULL;
}

s32 WFSi_ReadTableCallback(u32 id, void *dst, u32 off, u32 n) {
    s32 ret = 5;
    UnkSub_020ddba4 *s = GetSub_020ddba4(FS_GetArchiveBase(id));
    if (s != NULL) {
        MI_CpuCopy8(s->buf + off, dst, n);
        ret = 0;
    }
    return ret;
}

#pragma thumb reset
