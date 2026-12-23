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

extern void *gResourceManager;

u32 ResourceManager_GetFileSize(void *mgr, Hash_0203aa34 a, Hash_0203aa34 b);
void *ResourceManager_GetResource(void *mgr, Hash_0203aa34 a, Hash_0203aa34 b);
void DC_FlushRange(const void *p, u32 size);

#pragma thumb on

void Texture_GetData(UnkStruct_0203aa34 *p, void **tex, u32 *texSize, void **idx, u32 *idxSize, void **pltt, u32 *plttSize)
{
    *texSize = ResourceManager_GetFileSize(gResourceManager, p->f20, p->f24);
    *tex = ResourceManager_GetResource(gResourceManager, p->f20, p->f24);
    DC_FlushRange(*tex, *texSize);
    if (p->fmt == 5) {
        *idxSize = ResourceManager_GetFileSize(gResourceManager, p->f20, p->f28);
        *idx = ResourceManager_GetResource(gResourceManager, p->f20, p->f28);
        DC_FlushRange(*idx, *idxSize);
    } else {
        *idxSize = 0;
        *idx = NULL;
    }
    if (p->fmt != 7) {
        *plttSize = ResourceManager_GetFileSize(gResourceManager, p->f20, p->f2c);
        *pltt = ResourceManager_GetResource(gResourceManager, p->f20, p->f2c);
        DC_FlushRange(*pltt, *plttSize);
    } else {
        *plttSize = 0;
        *pltt = NULL;
    }
}

#pragma thumb reset
