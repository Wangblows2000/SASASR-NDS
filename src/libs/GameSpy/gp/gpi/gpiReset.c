#include <nitro/types.h>

#pragma thumb on

typedef struct UnkBuf_020a3a3c {
    void *data;         /* 0x0 */
    s32 pos;            /* 0x4 */
    s32 len;            /* 0x8 */
    s32 cap;            /* 0xc */
} UnkBuf_020a3a3c;

typedef struct UnkBuf2_020a3a3c {
    void *data;         /* 0x0 */
    s32 len;            /* 0x4 */
} UnkBuf2_020a3a3c;

typedef struct UnkStruct_020a3a3c {
    u8 pad0[0x110];
    char s110[0x1f];    /* 0x110 */
    char s12F[0x15];    /* 0x12f */
    char s144[0x54];    /* 0x144 */
    s32 unk198;         /* 0x198 */
    s32 unk19C;         /* 0x19c */
    s32 unk1A0;         /* 0x1a0 */
    u8 pad1A4[0x1f0 - 0x1a4];
    s32 unk1F0;         /* 0x1f0 */
    s32 unk1F4;         /* 0x1f4 */
    UnkBuf_020a3a3c b1F8;   /* 0x1f8 */
    UnkBuf2_020a3a3c b208;  /* 0x208 */
    UnkBuf_020a3a3c b210;   /* 0x210 */
    u8 pad220[0x234 - 0x220];
    s32 unk234;         /* 0x234 */
    s32 unk238;         /* 0x238 */
    s32 unk23C;         /* 0x23c */
    u8 pad240[0x3b8 - 0x240];
    char name[0x100];   /* 0x3b8 */
    char pass[0x100];   /* 0x4b8 */
    u8 pad5B8[4];
    s32 unk5BC;         /* 0x5bc */
    u8 pad5C0[4];
    void *reqs;        /* 0x5c4 */
    u8 pad5C8[0x5d0 - 0x5c8];
    s32 unk5D0;         /* 0x5d0 */
    s32 unk5D4;         /* 0x5d4 */
    u8 pad5D8[0x5e0 - 0x5d8];
    UnkBuf_020a3a3c b5E0;   /* 0x5e0 */
    UnkBuf_020a3a3c b5F0;   /* 0x5f0 */
    u8 pad600[0x630 - 0x600];
    s32 unk630;         /* 0x630 */
} UnkStruct_020a3a3c;

void gsifree(void *p);
void gpiStatusInfoKeysDestroy(UnkStruct_020a3a3c **conn);
s32 gpiStatusInfoKeysInit(UnkStruct_020a3a3c **pg);
void gpiDestroy(UnkStruct_020a3a3c **pg);
void gpiRemoveOperation(UnkStruct_020a3a3c **conn, void *req);
BOOL gpiProfileMap(UnkStruct_020a3a3c **conn, void (*cb)(void), s32 arg);
void gpiResetProfile(void);

#define FREE_NULL(p) do { gsifree(p); (p) = NULL; } while (0)

s32 gpiReset(UnkStruct_020a3a3c **conn) {
    UnkStruct_020a3a3c *g;
    s32 r;

    g = *conn;
    g->s110[0] = 0;
    g->s12F[0] = 0;
    g->s144[0] = 0;
    g->unk1F0 = -1;
    g->unk1F4 = 0;
    g->b1F8.len = 0;
    g->b1F8.cap = 0;
    g->b1F8.pos = 0;
    FREE_NULL(g->b1F8.data);
    g->b1F8.data = NULL;
    g->b208.len = 0;
    FREE_NULL(g->b208.data);
    g->b208.data = NULL;
    g->b210.len = 0;
    g->b210.cap = 0;
    g->b210.pos = 0;
    FREE_NULL(g->b210.data);
    g->b210.data = NULL;
    g->b5E0.len = 0;
    g->b5E0.cap = 0;
    g->b5E0.pos = 0;
    FREE_NULL(g->b5E0.data);
    g->b5E0.data = NULL;
    g->b5F0.len = 0;
    g->b5F0.cap = 0;
    g->b5F0.pos = 0;
    FREE_NULL(g->b5F0.data);
    g->b5F0.data = NULL;
    gpiStatusInfoKeysDestroy(conn);
    r = gpiStatusInfoKeysInit(&g);
    if (r != 0) {
        gpiDestroy(&g);
        return r;
    }
    g->unk234 = 2;
    while (g->reqs != NULL) {
        gpiRemoveOperation(conn, g->reqs);
    }
    g->reqs = NULL;
    g->unk5D0 = 0;
    gpiProfileMap(conn, gpiResetProfile, 0);
    g->unk19C = 0;
    g->unk1A0 = 0;
    g->unk198 = 0;
    g->unk238 = 0;
    g->unk5BC = 0;
    g->unk5D4 = 0;
    g->unk23C = -1;
    g->name[0] = 0;
    g->pass[0] = 0;
    g->unk630 = 0;
    return 0;
}

#pragma thumb reset
