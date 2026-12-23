#include <nitro/types.h>
#include <w23/ctx_0211bf5c.h>

#pragma thumb on

typedef struct {
    u8 lo : 4;
    u8 hi : 4;
} W60Nib_0206ece4;

typedef struct {
    W23AllocFn alloc;     /* 0x00 */
    W23FreeFn free;       /* 0x04 */
    u8 f8;                /* 0x08 */
    u8 f9;                /* 0x09 */
    u8 fa;                /* 0x0a */
    W60Nib_0206ece4 fb;   /* 0x0b */
    u32 fc;               /* 0x0c */
    u8 f10;               /* 0x10 */
} W60Param_0206ece4;

typedef struct {
    W23AllocFn alloc;  /* 0x00 */
    W23FreeFn free;    /* 0x04 */
    u8 flags;          /* 0x08 */
    u8 state;          /* 0x09 */
    u8 pada[0x16 - 0xa];
    u8 f16;            /* 0x16 */
} W60Ctx_0206ece4;

typedef struct {
    u8 pad0[0xd0a];
    u8 fd0a;           /* 0xd0a */
    struct { u8 v : 2; } fd0b; /* 0xd0b */
    struct {
        u8 mode : 4;   /* 0xd0c */
        u8 b4 : 1;
        u8 b5 : 1;
    } m;
    u8 padd0d[0xd18 - 0xd0d];
    u32 fd18;          /* 0xd18 */
    u8 fd1c;           /* 0xd1c */
} W60Blk10_0206ece4;

typedef struct {
    W23AllocFn alloc;
    W23FreeFn free;
    u32 f8;
} W60Blk8_0206ece4;

void MIi_CpuClear32(s32 v, void *p, u32 n);
void *DWCi_AC_AllocMemory(s32 mask, s32 size);
void DWCi_BM_GetApInfo(void);
s32 WCM_Init(void *p, u32 n);
void DWCi_AC_FreeAllMemory(void);

BOOL DWC_AC_Create(W60Param_0206ece4 *p) {
    s32 one = 1;
    W60Ctx_0206ece4 *c;
    W60Blk10_0206ece4 *b;
    W60Blk8_0206ece4 *b8;
    s32 r;

    sMemory_ac_main.cur = p->alloc(1, 0xcc);
    MIi_CpuClear32(0, sMemory_ac_main.cur, 0xcc);
    c = (W60Ctx_0206ece4 *)sMemory_ac_main.cur;
    c->alloc = p->alloc;
    c->free = p->free;
    c->state = one;
    c->f16 = one;
    c->flags = one;
    sMemory_ac_main.blk10 = DWCi_AC_AllocMemory(0x10, 0xd28);
    sMemory_ac_main.blk2 = DWCi_AC_AllocMemory(2, 0x2300);
    sMemory_ac_main.blk4 = DWCi_AC_AllocMemory(4, 0x58);
    sMemory_ac_main.blk8 = DWCi_AC_AllocMemory(8, 0xc);
    MIi_CpuClear32(0, sMemory_ac_main.blk10, 0xd28);
    MIi_CpuClear32(0, sMemory_ac_main.blk2, 0x2300);
    MIi_CpuClear32(0, sMemory_ac_main.blk4, 0x58);
    MIi_CpuClear32(0, sMemory_ac_main.blk8, 0xc);
    b = (W60Blk10_0206ece4 *)sMemory_ac_main.blk10;
    b->fd0a = p->f8;
    b->fd0b.v = p->f9;
    b->fd18 = p->fc;
    b->fd1c = p->f10;
    b8 = (W60Blk8_0206ece4 *)sMemory_ac_main.blk8;
    b8->alloc = p->alloc;
    b8->free = p->free;
    b8->f8 = 0;
    b->m.mode = p->fa;
    b->m.b4 = p->fb.lo;
    b->m.b5 = p->fb.hi;
    DWCi_BM_GetApInfo();
    r = WCM_Init(sMemory_ac_main.blk2, 0x2300);
    if (r == 1 || r > 4) {
        DWCi_AC_FreeAllMemory();
        return FALSE;
    }
    return one;
}

#pragma thumb reset
