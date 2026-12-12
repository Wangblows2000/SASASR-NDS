#include <nitro/types.h>

typedef struct {
    u32 v;
} Hash_0203aa34;

typedef struct {
    const void *vtbl;   /* 0x00 */
    u32 key;            /* 0x04 */
    s32 f8;             /* 0x08 */
    s32 fmt;            /* 0x0c */
    s32 f10;            /* 0x10 */
    s32 f14;            /* 0x14 */
    u32 texAddr;        /* 0x18 */
    u32 plttAddr;       /* 0x1c */
    Hash_0203aa34 f20;  /* 0x20 */
    Hash_0203aa34 f24;  /* 0x24 */
    Hash_0203aa34 f28;  /* 0x28 */
    Hash_0203aa34 f2c;  /* 0x2c */
} UnkStruct_0203aa34;

extern void *data_021145cc;

u32 func_02005e0c(void *mgr, Hash_0203aa34 a, Hash_0203aa34 b);
void *func_02005b18(void *mgr, Hash_0203aa34 a, Hash_0203aa34 b);
void func_020d752c(const void *p, u32 size);

#pragma thumb on

void func_0203aa34(UnkStruct_0203aa34 *p, void **tex, u32 *texSize, void **idx, u32 *idxSize, void **pltt, u32 *plttSize)
{
    *texSize = func_02005e0c(data_021145cc, p->f20, p->f24);
    *tex = func_02005b18(data_021145cc, p->f20, p->f24);
    func_020d752c(*tex, *texSize);
    if (p->fmt == 5) {
        *idxSize = func_02005e0c(data_021145cc, p->f20, p->f28);
        *idx = func_02005b18(data_021145cc, p->f20, p->f28);
        func_020d752c(*idx, *idxSize);
    } else {
        *idxSize = 0;
        *idx = NULL;
    }
    if (p->fmt != 7) {
        *plttSize = func_02005e0c(data_021145cc, p->f20, p->f2c);
        *pltt = func_02005b18(data_021145cc, p->f20, p->f2c);
        func_020d752c(*pltt, *plttSize);
    } else {
        *plttSize = 0;
        *pltt = NULL;
    }
}

#pragma thumb reset
