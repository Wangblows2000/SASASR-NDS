#include <nitro/types.h>
#include "w34/greq.h"
#include "w34/gbuf.h"

#pragma thumb on

typedef struct UnkStruct_0209f354 {
    s32 inUse;          /* 0x000 */
    s32 idx;            /* 0x004 */
    s32 serial;         /* 0x008 */
    s32 unkC;           /* 0x00c */
    s32 unk10;          /* 0x010 */
    s32 unk14;          /* 0x014 */
    s32 unk18;          /* 0x018 */
    s32 unk1C;          /* 0x01c */
    u16 unk20;          /* 0x020 */
    u8 pad22[2];
    s32 unk24;          /* 0x024 */
    s32 unk28;          /* 0x028 */
    s32 unk2C;          /* 0x02c */
    s32 unk30;          /* 0x030 */
    s32 unk34;          /* 0x034 */
    s32 unk38;          /* 0x038 */
    s32 unk3C;          /* 0x03c */
    s32 unk40;          /* 0x040 */
    s32 unk44;          /* 0x044 */
    s32 unk48;          /* 0x048 */
    s32 sock;           /* 0x04c */
    s32 unk50;          /* 0x050 */
    W34GBuf buf54;      /* 0x054 */
    W34GBuf buf78;      /* 0x078 */
    W34GBuf buf9C;      /* 0x09c */
    W34GBuf bufC0;      /* 0x0c0 */
    W34GBuf bufE4;      /* 0x0e4 */
    s32 unk108;         /* 0x108 */
    s32 unk10C;         /* 0x10c */
    s32 unk110;         /* 0x110 */
    s32 unk114;         /* 0x114 */
    s32 unk118;         /* 0x118 */
    s32 unk11C;         /* 0x11c */
    s32 unk120;         /* 0x120 */
    s32 unk124;         /* 0x124 */
    s32 unk128;         /* 0x128 */
    s32 unk12C;         /* 0x12c */
    s32 unk130;         /* 0x130 */
    s32 unk134;         /* 0x134 */
    u8 pad138[0x150 - 0x138];
    s32 unk150;         /* 0x150 */
    u8 pad154[4];
    s32 unk158;         /* 0x158 */
    s32 unk15C;         /* 0x15c */
    s32 unk160;         /* 0x160 */
    u8 pad164[0x184 - 0x164];
    s32 unk184;         /* 0x184 */
    s32 unk188;         /* 0x188 */
    u16 unk18C;         /* 0x18c */
    u8 pad18E[2];
    s32 unk190;         /* 0x190 */
    u8 pad194[0x1b0 - 0x194];
    s32 unk1B0;         /* 0x1b0 */
} UnkStruct_0209f354;

s32 ghiFindFreeSlot(void);
void memset(void *dst, s32 val, u32 size);
BOOL ghiInitBuffer(void *owner, W34GBuf *b, s32 size, s32 grow);
BOOL ghiFreeConnection(UnkStruct_0209f354 *c);

UnkStruct_0209f354 *ghiNewConnection(void) {
    s32 idx;
    UnkStruct_0209f354 *r;
    BOOL ok;
    ghiLock();
    idx = ghiFindFreeSlot();
    if (idx == -1) {
        ghiUnlock();
        return NULL;
    }
    r = (UnkStruct_0209f354 *)sGhiConnectionTable.reqs[idx];
    memset(r, 0, sizeof(UnkStruct_0209f354));
    r->inUse = 1;
    r->idx = idx;
    r->serial = sGhiConnectionTable.unk8++;
    r->unkC = 0;
    r->unk10 = 0;
    r->unk14 = 0;
    r->unk18 = 0;
    r->unk1C = 0;
    r->unk20 = 0;
    r->unk24 = 0;
    r->unk2C = 0;
    r->unk30 = 0;
    r->unk34 = 0;
    r->unk38 = 0;
    r->unk3C = 0;
    r->unk40 = 0;
    r->unk44 = 0;
    r->unk48 = 0;
    r->sock = -1;
    r->unk50 = 0;
    r->unk108 = 0;
    r->unk10C = 0;
    r->unk110 = 0;
    r->unk114 = 0;
    r->unk118 = 0;
    r->unk11C = 0;
    r->unk120 = 0;
    r->unk124 = 0;
    r->unk128 = -1;
    r->unk12C = 0;
    r->unk130 = 0;
    r->unk134 = 0;
    r->unk150 = 0;
    r->unk158 = 0;
    r->unk15C = 0;
    r->unk160 = 0;
    r->unk184 = 500;
    r->unk18C = 80;
    r->unk188 = 0;
    r->unk190 = 0;
    r->unk1B0 = 0;
    ok = ghiInitBuffer(r, &r->buf54, 0x800, 0x1000);
    if (ok) ok = ghiInitBuffer(r, &r->buf78, 0x800, 0x400);
    if (ok) ok = ghiInitBuffer(r, &r->buf9C, 0x800, 0x800);
    if (ok) ok = ghiInitBuffer(r, &r->bufC0, 0x800, 0x400);
    if (!ok) {
        ghiFreeConnection(r);
        ghiUnlock();
        return NULL;
    }
    sGhiConnectionTable.active++;
    ghiUnlock();
    return r;
}

#pragma thumb reset
