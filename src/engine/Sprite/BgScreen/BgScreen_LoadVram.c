#include <nitro/types.h>

typedef struct {
    u8 pad0[0x10];
    void *f10;
} Res_0203d52c;

typedef struct {
    u8 pad0[0x10];
    Res_0203d52c *res;  /* 0x10 */
    u8 pad14[0x38 - 0x14];
    void *f38;          /* 0x38 */
    void *f3c;          /* 0x3c */
    u8 pad40[4];
    u8 f44;             /* 0x44 */
    u8 f45;             /* 0x45 */
    u8 pad46[0x4c - 0x46];
    s32 count;          /* 0x4c */
} B_0203d52c;

typedef struct {
    u8 pad0[8];
    void *f8;
} CI_0203d52c;

typedef struct {
    CI_0203d52c *f0;
} C_0203d52c;

typedef struct {
    u8 pad0[0x10];
    void *f10;
} A_0203d52c;

typedef struct {
    A_0203d52c *a;      /* 0x00 */
    B_0203d52c *b;      /* 0x04 */
    C_0203d52c *c;      /* 0x08 */
    u32 flags;          /* 0x0c */
    u8 pad10[4];
    void *f14;          /* 0x14 */
    void *f18;          /* 0x18 */
    void *f1c;          /* 0x1c */
    void *f20;          /* 0x20 */
    u8 f24;             /* 0x24 */
    u8 f25;             /* 0x25 */
} UnkStruct_0203d52c;

extern void *kMainBgSelect[];
extern void *kSubBgSelect[];

void *BgVram_AllocChar(s32 type, void *p);
void *BgVram_AllocScreen(s32 type, void *p);
void NNS_G2dBGSetup(void *fn, CI_0203d52c *c, void *b, void *a, s32 x, s32 y, void *p1, void *p2);

#pragma thumb on

void BgScreen_LoadVram(UnkStruct_0203d52c *p, s32 idx)
{
    if (p->flags & 1) {
        if (!p->f24) {
            if (!p->b->f44) {
                p->f14 = BgVram_AllocChar(1, p->b->res->f10);
                p->b->f44 = 1;
                p->b->f38 = p->f14;
            } else {
                p->f14 = p->b->f38;
            }
            p->f18 = BgVram_AllocScreen(1, p->c->f0->f8);
            p->f24 = 1;
        }
        NNS_G2dBGSetup(kMainBgSelect[idx], p->c->f0, p->b->res, p->a->f10, 0, 0, p->f18, p->f14);
    }
    if (p->flags & 2) {
        if (!p->f25) {
            if (!p->b->f45) {
                p->f1c = BgVram_AllocChar(2, p->b->res->f10);
                p->b->f45 = 1;
                p->b->f3c = p->f1c;
            } else {
                p->f1c = p->b->f3c;
            }
            p->f20 = BgVram_AllocScreen(2, p->c->f0->f8);
            p->f25 = 1;
        }
        NNS_G2dBGSetup(kSubBgSelect[idx], p->c->f0, p->b->res, p->a->f10, 0, 0, p->f20, p->f1c);
    }
    p->b->count++;
}

#pragma thumb reset
