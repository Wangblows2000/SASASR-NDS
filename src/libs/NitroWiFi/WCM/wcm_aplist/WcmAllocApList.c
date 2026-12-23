#include <nitro/types.h>
#include <w39/dwcctx.h>

#pragma thumb on

typedef struct UnkEnt_020b585c UnkEnt_020b585c;
struct UnkEnt_020b585c {
    u8 used;
    u8 pad1;
    u16 f2;
    u32 f4;
    UnkEnt_020b585c *next;
    UnkEnt_020b585c *prev;
    u8 data[0xd0 - 0x10];
};

typedef struct {
    u32 count;
    UnkEnt_020b585c *tail;
    UnkEnt_020b585c *head;
    UnkEnt_020b585c ents[1];
} UnkPool_020b585c;

W39Ctx *WCMi_GetSystemWork(void);

UnkEnt_020b585c *WcmAllocApList(void) {
    W39Ctx *ctx = WCMi_GetSystemWork();
    UnkPool_020b585c *p;
    UnkEnt_020b585c *e;
    e = 0;
    p = (UnkPool_020b585c *)ctx->f12c4;
    if (p != 0 && ctx->f12c8 > 12) {
        u32 n = (ctx->f12c8 - 12) / 0xd0;
        if (n != 0 && n > p->count) {
            u32 i;
            for (i = 0; i < n; i++) {
                e = (UnkEnt_020b585c *)((u32)p + 0xc + i * sizeof(UnkEnt_020b585c));
                if (e->used == 0) {
                    break;
                }
            }
            if (i < n) {
                e->used = 1;
                e->f4 = p->count;
                e->prev = 0;
                e->next = p->head;
                p->head = e;
                if (e->next != 0) {
                    e->next->prev = e;
                } else {
                    p->tail = e;
                }
                p->count++;
            }
        }
    }
    return e;
}

#pragma thumb reset
