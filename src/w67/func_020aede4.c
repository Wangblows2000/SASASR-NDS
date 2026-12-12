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

void *func_020aec04(UnkMgr_020aede4 *m, u32 addr, u16 port);
UnkPeer_020aede4 *func_020aedd8(void);
void func_020e12e0(void *p, s32 v, u32 n);
u32 func_0209c198(void);
BOOL func_020accf8(void *p, s32 size);
void *func_0209adf8(s32 a, s32 b, void *cmp);
void func_0209b1b0(void *set, void *item);
void func_0209c69c(void *p);
void func_0209ae30(void *p);

s32 func_020aede4(UnkMgr_020aede4 *m, void **out, u32 addr, u16 port) {
    UnkPeer_020aede4 *p = NULL;

    if (func_020aec04(m, addr, port)) {
        return 5;
    }
    p = func_020aedd8();
    if (p == NULL) {
        goto fail;
    }
    func_020e12e0(p, 0, sizeof(UnkPeer_020aede4));
    p->addr = addr;
    p->port = port;
    p->mgr = m;
    p->f1c = func_0209c198();
    p->f88 = p->f1c;
    p->f64 = 0;
    p->f66 = 0;
    if (!func_020accf8(&p->f44, m->f3c)) {
        goto fail;
    }
    if (!func_020accf8(&p->f50, m->f38)) {
        goto fail;
    }
    p->f5c = func_0209adf8(0x10, 0x40, NULL);
    if (p->f5c == NULL) {
        goto fail;
    }
    p->f60 = func_0209adf8(0x10, 0x40, NULL);
    if (p->f60 == NULL) {
        goto fail;
    }
    p->f98 = func_0209adf8(4, 2, NULL);
    if (p->f98 == NULL) {
        goto fail;
    }
    p->f9c = func_0209adf8(4, 2, NULL);
    if (p->f9c == NULL) {
        goto fail;
    }
    func_0209b1b0(m->fc, &p);
    *out = func_020aec04(m, addr, port);
    if (*out != NULL) {
        return 0;
    }
fail:
    if (p != NULL) {
        func_0209c69c(p->f44);
        func_0209c69c(p->f50);
        if (p->f5c != NULL) {
            func_0209ae30(p->f5c);
        }
        if (p->f60 != NULL) {
            func_0209ae30(p->f60);
        }
        if (p->f98 != NULL) {
            func_0209ae30(p->f98);
        }
        if (p->f9c != NULL) {
            func_0209ae30(p->f9c);
        }
        func_0209c69c(p);
    }
    return 1;
}

#pragma thumb reset
