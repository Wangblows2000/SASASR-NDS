#include <nitro/types.h>

typedef struct {
    u8 pad0[0x80];
    void **f80;
    void **f84;
    u8 pad88[0x44];
    void *fcc;
    void *fd0;
    void *fd4;
    void *fd8;
    s8 fdc;
    u8 paddd[3];
    u32 fe0;
} UnkStruct_02057414;

extern void *data_02109308[];
extern char data_02109558[];
extern char data_02109568[];
extern u8 data_02118b2c;

void *func_020567ac(u32 size, u32 n, u32 flag);
void *func_02056044(void *p, u32 a, u32 b, void *c);
void *func_02056094(void *p, const char *name);
void func_02056fd8(char *, const char *, ...);
void func_020562bc(s32 n, const char *s);
void func_020562e4(void *p);
void func_020566a8(void *p);
void func_020566e0(void *p);

#pragma thumb on
BOOL func_02057414(UnkStruct_02057414 *o, u32 a, u32 b, u32 c, u32 d, s8 n)
{
    char buf[0x20];
    void *p;
    u8 i;
    s32 cnt;

    if (o->fd4 != NULL) {
        return TRUE;
    }
    if (o->fe0 != 0) {
        return TRUE;
    }
    p = func_020567ac(0x38, 1, 0);
    if (p != NULL) {
        p = func_02056044(p, a, b, data_02109308[2]);
    }
    o->fd4 = p;
    p = func_020567ac(0x38, 1, 0);
    if (p != NULL) {
        p = func_02056044(p, c, d, data_02109308[12]);
    }
    o->fcc = p;
    p = func_020567ac(0x38, 1, 0);
    if (p != NULL) {
        p = func_02056094(p, data_02109308[1]);
    }
    o->fd8 = p;
    p = func_020567ac(0x38, 1, 0);
    if (p != NULL) {
        p = func_02056094(p, data_02109308[6]);
    }
    o->fd0 = p;
    cnt = n;
    o->fdc = cnt;
    func_020562bc(cnt * 2 + 4, data_02109558);
    func_020562e4(o->fd4);
    func_020562e4(o->fcc);
    func_020562e4(o->fd8);
    func_020562e4(o->fd0);
    i = 0;
    if ((o->f84 = func_020567ac(4, cnt, 0)) == NULL) {
        return TRUE;
    }
    o->f80 = func_020567ac(4, cnt, i);
    if (o->f84 == NULL) {
        return TRUE;
    }
    for (; i < cnt; i++) {
        func_02056fd8(buf, data_02109568, data_02109308[0], i);
        p = func_020567ac(0x38, 1, 0);
        if (p != NULL) {
            p = func_02056094(p, buf);
        }
        if (p != NULL) {
            o->f80[i] = p;
            func_020562e4(p);
        }
        func_02056fd8(buf, data_02109568, data_02109308[9], i);
        p = func_020567ac(0x38, 1, 0);
        if (p != NULL) {
            p = func_02056094(p, buf);
        }
        if (p != NULL) {
            o->f84[i] = p;
            func_020562e4(p);
        }
    }
    func_020566a8(data_02109308[5]);
    func_020566e0(data_02109308[13]);
    data_02118b2c = 1;
    o->fe0 = 1;
    return FALSE;
}
#pragma thumb reset
