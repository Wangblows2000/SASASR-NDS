#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xc];
    void *fc;
    u8 pad10[0x28];
    s32 f38;
    s32 f3c;
} UnkMgr_020aede4;

typedef struct {
    u32 addr;
    u16 port;
    u8 pad06[2];
    UnkMgr_020aede4 *mgr;
    u8 pad0c[0x10];
    u32 f1c;
    u8 pad20[0x24];
    void *f44;
    u8 pad48[8];
    void *f50;
    u8 pad54[8];
    void *f5c;
    void *f60;
    u16 f64;
    u16 f66;
    u8 pad68[0x20];
    u32 f88;
    u8 pad8c[0xc];
    void *f98;
    void *f9c;
} UnkPeer_020aede4;

void *gti2SocketFindConnection(UnkMgr_020aede4 *m, u32 addr, u16 port);
UnkPeer_020aede4 *gti2AllocateConnection(void);
void memset(void *p, s32 v, u32 n);
u32 current_time(void);
BOOL gti2AllocateBuffer(void *p, s32 size);
void *ArrayNew(s32 a, s32 b, void *cmp);
void TableEnter(void *set, void *item);
void gsifree(void *p);
void ArrayFree(void *p);

s32 gti2NewSocketConnection(UnkMgr_020aede4 *m, void **out, u32 addr, u16 port) {
    UnkPeer_020aede4 *p = NULL;

    if (gti2SocketFindConnection(m, addr, port)) {
        return 5;
    }
    p = gti2AllocateConnection();
    if (p == NULL) {
        goto fail;
    }
    memset(p, 0, sizeof(UnkPeer_020aede4));
    p->addr = addr;
    p->port = port;
    p->mgr = m;
    p->f1c = current_time();
    p->f88 = p->f1c;
    p->f64 = 0;
    p->f66 = 0;
    if (!gti2AllocateBuffer(&p->f44, m->f3c)) {
        goto fail;
    }
    if (!gti2AllocateBuffer(&p->f50, m->f38)) {
        goto fail;
    }
    p->f5c = ArrayNew(0x10, 0x40, NULL);
    if (p->f5c == NULL) {
        goto fail;
    }
    p->f60 = ArrayNew(0x10, 0x40, NULL);
    if (p->f60 == NULL) {
        goto fail;
    }
    p->f98 = ArrayNew(4, 2, NULL);
    if (p->f98 == NULL) {
        goto fail;
    }
    p->f9c = ArrayNew(4, 2, NULL);
    if (p->f9c == NULL) {
        goto fail;
    }
    TableEnter(m->fc, &p);
    *out = gti2SocketFindConnection(m, addr, port);
    if (*out != NULL) {
        return 0;
    }
fail:
    if (p != NULL) {
        gsifree(p->f44);
        gsifree(p->f50);
        if (p->f5c != NULL) {
            ArrayFree(p->f5c);
        }
        if (p->f60 != NULL) {
            ArrayFree(p->f60);
        }
        if (p->f98 != NULL) {
            ArrayFree(p->f98);
        }
        if (p->f9c != NULL) {
            ArrayFree(p->f9c);
        }
        gsifree(p);
    }
    return 1;
}

#pragma thumb reset
