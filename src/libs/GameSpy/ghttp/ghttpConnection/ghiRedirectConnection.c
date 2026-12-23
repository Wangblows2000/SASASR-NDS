#include <nitro/types.h>
#include "w34/greq.h"
#include "w34/gbuf.h"

#pragma thumb on

extern char data_0210f740[];
extern char data_0210f758[];
extern char data_0210f780[];

typedef struct UnkStruct_0209f650 {
    u8 pad0[0x10];
    s32 unk10;          /* 0x010 */
    void *unk14;        /* 0x014 */
    void *unk18;        /* 0x018 */
    s32 unk1C;          /* 0x01c */
    u16 unk20;          /* 0x020 */
    u8 pad22[2];
    void *unk24;        /* 0x024 */
    u8 pad28[0x4c - 0x28];
    s32 sock;           /* 0x04c */
    u8 pad50[4];
    W34GBuf buf54;      /* 0x054 */
    W34GBuf buf78;      /* 0x078 */
    W34GBuf buf9C;      /* 0x09c */
    W34GBuf bufC0;      /* 0x0c0 */
    u8 padE4[0x10c - 0xe4];
    s32 unk10C;         /* 0x10c */
    s32 unk110;         /* 0x110 */
    s32 unk114;         /* 0x114 */
    s32 unk118;         /* 0x118 */
    s32 unk11C;         /* 0x11c */
    u8 pad120[0x12c - 0x120];
    void *unk12C;       /* 0x12c */
    s32 unk130;         /* 0x130 */
    u8 pad134[0x154 - 0x134];
    s32 unk154;         /* 0x154 */
    u8 pad158[0x190 - 0x158];
    s32 unk190;         /* 0x190 */
    s32 unk194;         /* 0x194 */
    s32 unk198;         /* 0x198 */
    u8 pad19C[0x1a4 - 0x19c];
    void (*cb1A4)(struct UnkStruct_0209f650 *c, s32 *sub); /* 0x1a4 */
    u8 pad1A8[0x1b0 - 0x1a8];
    void *unk1B0;       /* 0x1b0 */
} UnkStruct_0209f650;

void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
void gsiCancelResolvingThread(void *p);
void shutdown(s32 sock, s32 how);
void closesocket(s32 sock);
void ghiResetBuffer(W34GBuf *b);
s32 strncmp(const void *a, const void *b, u32 n);

void ghiRedirectConnection(UnkStruct_0209f650 *c) {
    gsDebugFormat(8, 3, 0x10, data_0210f740);
    c->unk10 = 0;
    if (c->unk1B0 != NULL) {
        gsDebugFormat(8, 3, 0x10, data_0210f758);
        gsiCancelResolvingThread(c->unk1B0);
        gsifree(c->unk1B0);
        c->unk1B0 = NULL;
    }
    gsifree(c->unk14);
    c->unk14 = c->unk12C;
    c->unk12C = NULL;
    gsifree(c->unk18);
    c->unk18 = NULL;
    c->unk1C = 0;
    c->unk20 = 0;
    gsifree(c->unk24);
    c->unk24 = NULL;
    shutdown(c->sock, 2);
    closesocket(c->sock);
    c->sock = -1;
    ghiResetBuffer(&c->buf54);
    ghiResetBuffer(&c->buf78);
    ghiResetBuffer(&c->buf9C);
    ghiResetBuffer(&c->bufC0);
    c->unk10C = 0;
    c->unk110 = 0;
    c->unk114 = 0;
    c->unk118 = 0;
    c->unk11C = 0;
    c->unk154 = 0;
    if (c->unk198 != 0) {
        if (c->cb1A4 != NULL) {
            c->cb1A4(c, &c->unk190);
        }
        c->unk198 = 0;
        if (strncmp(data_0210f780, c->unk14, 8) != 0) {
            c->unk194 = 0;
            c->unk190 = 0;
        }
    }
    c->unk130++;
}

#pragma thumb reset
