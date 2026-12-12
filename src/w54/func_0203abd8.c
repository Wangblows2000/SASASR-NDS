#include <nitro/types.h>

typedef struct {
    u8 name[0x10];
    u32 size;   /* 0x10 */
    u32 info;   /* 0x14 */
} Entry_0203abd8;

typedef struct {
    u32 f0;
    u32 numTex;     /* 0x04 */
    u32 numPltt;    /* 0x08 */
    u32 texKey;     /* 0x0c */
    u32 plttKey;    /* 0x10 */
    Entry_0203abd8 first; /* 0x14 */
} UnkStruct_0203abd8;

extern u32 (*data_0211399c)(u32 size, BOOL is4x4, BOOL transient);
extern u32 (*data_021139a4)(u32 size, BOOL is4pltt, BOOL transient);

void func_020cf4c8(void);
void func_020cf500(const void *src, u32 addr, u32 size);
void func_020cf5c8(void);
void func_020cf5f8(void);
void func_020cf618(const void *src, u32 addr, u32 size);
void func_020cf660(void);

#pragma thumb on

#define NEXT_0203abd8(e) ((Entry_0203abd8 *)((u8 *)((e) + 1) + (e)->size))

static inline void GetSizes_0203abd8(UnkStruct_0203abd8 *p, u32 *texSize, u32 *plttSize)
{
    Entry_0203abd8 *e;
    u32 i;

    e = &p->first;
    *texSize = 0;
    for (i = 0; i < p->numTex; i++) {
        *texSize += e->size;
        e = NEXT_0203abd8(e);
    }
    *plttSize = 0;
    for (i = 0; i < p->numPltt; i++) {
        *plttSize += (e->size + 15) & ~15;
        e = NEXT_0203abd8(e);
    }
}

static inline void Load_0203abd8(UnkStruct_0203abd8 *p)
{
    Entry_0203abd8 *e;
    u32 i;
    u32 addr;

    func_020cf4c8();
    addr = (p->texKey & 0xffff) << 3;
    e = &p->first;
    for (i = 0; i < p->numTex; i++) {
        func_020cf500(e + 1, addr, e->size);
        e->info = (e->info & 0xffff0000) | (u16)(addr >> 3);
        addr += e->size;
        e = NEXT_0203abd8(e);
    }
    func_020cf5c8();
    func_020cf5f8();
    addr = (p->plttKey & 0xffff) << 3;
    for (i = 0; i < p->numPltt; i++) {
        func_020cf618(e + 1, addr, e->size);
        e->info = addr;
        addr = (addr + e->size + 15) & ~15;
        e = NEXT_0203abd8(e);
    }
    func_020cf660();
}

void func_0203abd8(UnkStruct_0203abd8 *p, u32 texKey, u32 plttKey)
{
    Entry_0203abd8 *e;
    u32 i;
    u32 texSize;
    u32 plttSize;
    u32 addr;

    GetSizes_0203abd8(p, &texSize, &plttSize);
    if (texKey == 0) {
        p->texKey = (*data_0211399c)(texSize, FALSE, FALSE);
    } else {
        p->texKey = texKey;
    }
    if (plttKey == 0) {
        p->plttKey = (*data_021139a4)(plttSize, FALSE, FALSE);
    } else {
        p->plttKey = plttKey;
    }
    Load_0203abd8(p);
}

#pragma thumb reset
