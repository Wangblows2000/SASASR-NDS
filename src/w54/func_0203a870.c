#include <nitro/types.h>

typedef struct {
    u32 v;
} Hash_0203a870;

typedef struct {
    const void *vtbl;   /* 0x00 */
    u32 key;            /* 0x04 */
    s32 f8;             /* 0x08 */
    s32 fmt;            /* 0x0c */
    s32 f10;            /* 0x10 */
    s32 f14;            /* 0x14 */
    u32 texAddr;        /* 0x18 */
    u32 plttAddr;       /* 0x1c */
    Hash_0203a870 f20;  /* 0x20 */
    Hash_0203a870 f24;  /* 0x24 */
    Hash_0203a870 f28;  /* 0x28 */
    Hash_0203a870 f2c;  /* 0x2c */
    u8 f30;             /* 0x30 */
    u8 pad31[3];
    u32 texKey;         /* 0x34 */
    u32 plttKey;        /* 0x38 */
} UnkStruct_0203a870;

extern u8 data_02114f5d;
extern u32 (*data_0211399c)(u32 size, BOOL is4x4, BOOL transient);
extern u32 (*data_021139a4)(u32 size, BOOL is4pltt, BOOL transient);
extern void *data_021145cc;

void func_020c6050(void);
void func_0203aa34(UnkStruct_0203a870 *p, void **tex, u32 *texSize, void **idx, u32 *idxSize, void **pltt, u32 *plttSize);
void func_020cf4c8(void);
void func_020cf500(const void *src, u32 addr, u32 size);
void func_020cf5c8(void);
void func_020cf5f8(void);
void func_020cf618(const void *src, u32 addr, u32 size);
void func_020cf660(void);
void func_02005c60(void *mgr, Hash_0203a870 a, Hash_0203a870 b);

#pragma thumb on

static inline void Load_0203a870(UnkStruct_0203a870 *p, const void *tex, u32 texKey, const void *idx, u32 idxSize, const void *pltt, u32 plttKey)
{
    u32 addr;

    func_020cf4c8();
    addr = (texKey & 0xffff) << 3;
    func_020cf500(tex, addr, ((texKey & 0x7fff0000) >> 16) << 4);
    if (p->fmt == 5) {
        func_020cf500(idx, 0x20000 + ((addr & 0x1ffff) >> 1) + ((addr & 0x40000) >> 2), idxSize);
    }
    func_020cf5c8();
    if (p->fmt != 7) {
        func_020cf5f8();
        func_020cf618(pltt, (plttKey & 0xffff) << 3, ((plttKey & 0xffff0000) >> 16) << 3);
        func_020cf660();
    }
}

static inline void Alloc_0203a870(UnkStruct_0203a870 *p, u32 texSize, u32 plttSize, u32 texKey, u32 plttKey)
{
    if (texKey == 0) {
        p->texKey = (*data_0211399c)(texSize, p->fmt == 5 ? TRUE : FALSE, FALSE);
    } else {
        p->texKey = texKey;
    }
    p->texAddr = (p->texKey & 0xffff) << 3;
    if (p->fmt != 7) {
        if (plttKey == 0) {
            p->plttKey = (*data_021139a4)(plttSize, FALSE, FALSE);
        } else {
            p->plttKey = plttKey;
        }
        p->plttAddr = (p->plttKey & 0xffff) << 3;
    }
}

void func_0203a870(UnkStruct_0203a870 *p, u32 texKey, u32 plttKey)
{
    u32 texSize;
    u32 idxSize;
    u32 plttSize;
    void *tex;
    void *idx;
    void *pltt;

    data_02114f5d = 1;
    func_020c6050();
    func_0203aa34(p, &tex, &texSize, &idx, &idxSize, &pltt, &plttSize);
    Alloc_0203a870(p, texSize, plttSize, texKey, plttKey);
    Load_0203a870(p, tex, p->texKey, idx, idxSize, pltt, p->plttKey);
    if (p->fmt != 7) {
        func_02005c60(data_021145cc, p->f20, p->f2c);
    }
    if (p->fmt == 5) {
        func_02005c60(data_021145cc, p->f20, p->f28);
    }
    func_02005c60(data_021145cc, p->f20, p->f24);
    data_02114f5d = 0;
}

#pragma thumb reset
