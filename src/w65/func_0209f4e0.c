#include <nitro/types.h>
#include "w34/greq.h"
#include "w34/gbuf.h"

#pragma thumb on

typedef struct UnkStruct_0209f4e0 {
    s32 inUse;          /* 0x000 */
    s32 idx;            /* 0x004 */
    u8 pad8[0x14 - 0x8];
    void *unk14;        /* 0x014 */
    void *unk18;        /* 0x018 */
    u8 pad1C[0x24 - 0x1c];
    void *unk24;        /* 0x024 */
    u8 pad28[4];
    void *unk2C;        /* 0x02c */
    u8 pad30[0x4c - 0x30];
    s32 sock;           /* 0x04c */
    u8 pad50[4];
    W34GBuf buf54;      /* 0x054 */
    W34GBuf buf78;      /* 0x078 */
    W34GBuf buf9C;      /* 0x09c */
    W34GBuf bufC0;      /* 0x0c0 */
    W34GBuf bufE4;      /* 0x0e4 */
    u8 pad108[0x12c - 0x108];
    void *unk12C;       /* 0x12c */
    u8 pad130[0x160 - 0x130];
    void *unk160;       /* 0x160 */
    s32 unk164;         /* 0x164 */
    u8 pad168[0x188 - 0x168];
    void *unk188;       /* 0x188 */
    u8 pad18C[4];
    u8 sub[8];          /* 0x190 */
    s32 unk198;         /* 0x198 */
    u8 pad19C[0x1a4 - 0x19c];
    void (*cb1A4)(struct UnkStruct_0209f4e0 *c, void *sub); /* 0x1a4 */
} UnkStruct_0209f4e0;

void func_0209bd20(s32 sock, s32 how);
void func_0209bd10(s32 sock);
void func_0209eb9c(W34GBuf *b);
void func_020a13b8(UnkStruct_0209f4e0 *c);
BOOL func_020a0f1c(void *p);
void func_020a0f20(void *p);

BOOL func_0209f4e0(UnkStruct_0209f4e0 *c) {
    if (c == NULL) {
        return FALSE;
    }
    if (c->inUse == 0) {
        return FALSE;
    }
    if (c->idx < 0) {
        return FALSE;
    }
    if (c->idx >= data_02121010.count) {
        return FALSE;
    }
    func_0209efe4();
    func_0209c69c(c->unk14);
    func_0209c69c(c->unk18);
    func_0209c69c(c->unk24);
    func_0209c69c(c->unk2C);
    func_0209c69c(c->unk12C);
    func_0209c69c(c->unk188);
    if (c->sock != -1) {
        func_0209bd20(c->sock, 2);
        func_0209bd10(c->sock);
    }
    func_0209eb9c(&c->buf54);
    func_0209eb9c(&c->buf78);
    func_0209eb9c(&c->buf9C);
    func_0209eb9c(&c->bufC0);
    func_0209eb9c(&c->bufE4);
    if (c->unk164 != 0) {
        func_020a13b8(c);
    }
    if (c->unk160 != NULL && func_020a0f1c(c->unk160)) {
        func_020a0f20(c->unk160);
        c->unk160 = NULL;
    }
    if (c->unk198 != 0) {
        if (c->cb1A4 != NULL) {
            c->cb1A4(c, c->sub);
        }
        c->unk198 = 0;
    }
    c->inUse = 0;
    data_02121010.active--;
    func_0209efe8();
    return TRUE;
}

#pragma thumb reset
