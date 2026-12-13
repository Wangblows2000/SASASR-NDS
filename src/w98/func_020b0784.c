#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 f0;             /* 0x000 */
    char name[0x40];    /* 0x004 */
    char key[0x40];     /* 0x044 */
    u8 rnd[4];          /* 0x084 */
    s32 f88;            /* 0x088 */
    s32 f8c;            /* 0x08c */
    s32 f90;            /* 0x090 */
    s32 f94;            /* 0x094 */
    s32 f98;            /* 0x098 */
    s32 f9c;            /* 0x09c */
    s32 fa0;            /* 0x0a0 */
    s32 fa4;            /* 0x0a4 */
    s32 fa8;            /* 0x0a8 */
    s32 fac;            /* 0x0ac */
    s32 fb0;            /* 0x0b0 */
    s32 fb4;            /* 0x0b4 */
    s32 fb8;            /* 0x0b8 */
    s32 fbc;            /* 0x0bc */
    s32 fc0;            /* 0x0c0 */
    s32 fc4;            /* 0x0c4 */
    s32 fc8;            /* 0x0c8 */
    u8 fcc[4];          /* 0x0cc */
    u32 ip;             /* 0x0d0 */
    s32 fd4;            /* 0x0d4 */
    s32 fd8[10];        /* 0x0d8 */
    s32 f100;           /* 0x100 */
    s32 f104;           /* 0x104 */
    u16 f108;           /* 0x108 */
    u8 pad10a[2];
    s32 f10c;           /* 0x10c */
    u8 f110;            /* 0x110 */
    u8 pad111[3];
    u8 tab[0xc80];      /* 0x114 */
} Obj_020b0784;

extern char data_021128b0[];
extern Obj_020b0784 data_02111b1c;
extern char data_02121a28[];
extern char data_021128c4[];
extern char data_021128e4[];
extern char data_021128f8[];
extern char data_02112918[];

void func_0209c578(s32 type, s32 cat, s32 level, const char *fmt, ...);
void *func_0209c67c(u32 size);
u32 func_0209c198(void);
void func_020e2b5c(u32 seed);
s32 func_020e2b34(void);
char *func_020e37a0(char *d, const char *s);
void *func_020e12e0(void *d, s32 c, u32 n);
void func_020b0d0c(void);
s32 func_020d680c(char *buf, const char *fmt, ...);
s32 func_020b0d4c(const char *host, u16 port, void *out, s32 a);
char *func_020b8e1c(u32 ip);

s32 func_020b0784(Obj_020b0784 **pp, s32 a1, s32 a2, const char *name, const char *key,
                  s32 s1, s32 s2, s32 s3, s32 s4, s32 s5, s32 s6, s32 s7, s32 s8, s32 s9) {
    char host[0x40];
    char c;
    s32 r;
    s32 i;
    Obj_020b0784 *o;

    func_0209c578(3, 4, 0x40, data_021128b0);
    if (pp == NULL) {
        o = &data_02111b1c;
    } else {
        o = func_0209c67c(sizeof(Obj_020b0784));
        *pp = o;
    }
    func_020e2b5c(func_0209c198());
    func_020e37a0(o->name, name);
    func_020e37a0(o->key, key);
    o->fc0 = a2;
    o->fac = 0;
    o->fb0 = 0;
    o->f0 = a1;
    o->fb8 = 1;
    o->f10c = s9;
    o->f88 = s3;
    o->f8c = s4;
    o->f90 = s5;
    o->f94 = s6;
    o->f98 = s7;
    o->f9c = s8;
    o->fa0 = 0;
    o->fa4 = 0;
    o->fd4 = 0;
    o->fbc = s1;
    o->fc4 = 0;
    o->fc8 = s2;
    o->f104 = 0;
    o->f108 = 0;
    o->fa8 = 0;
    o->fb4 = 0;
    o->f110 = 0;
    for (i = 0; i < 4; i++)
        o->rnd[i] = func_020e2b34() % 0xff;
    for (i = 0; i < 10; i++)
        o->fd8[i] = -1;
    o->f100 = 0;
    func_020e12e0(o->tab, 0, sizeof(o->tab));
    func_020b0d0c();
    if (s1 != 0) {
        c = data_02121a28[0];
        if (c == 0)
            func_020d680c(host, data_021128c4, name);
        r = func_020b0d4c(c != 0 ? (char *)data_02121a28 : host, 0x6cfc, o->fcc, 0);
        if (r == 1)
            func_0209c578(3, 0, 0x10, data_021128e4, c != 0 ? (char *)data_02121a28 : host,
                          func_020b8e1c(o->ip));
        else
            func_0209c578(3, 0, 1, data_021128f8, c != 0 ? (char *)data_02121a28 : host);
    } else {
        r = 1;
    }
    if (r == 0) {
        func_0209c578(3, 4, 1, data_02112918);
        return 3;
    }
    return 0;
}

#pragma thumb reset
