#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char *nick;         /* 0x00 */
    char *uniq;         /* 0x04 */
    char *email;        /* 0x08 */
    char *first;        /* 0x0c */
    char *last;         /* 0x10 */
    char *home;         /* 0x14 */
    s32 f18;            /* 0x18 */
    char f1c[0xb];      /* 0x1c */
    char f27[5];        /* 0x27 */
    s32 f2c;            /* 0x2c */
    s32 f30;            /* 0x30 */
    char f34[0x80];     /* 0x34 */
    s32 fb4;            /* 0xb4 */
    s32 fb8;            /* 0xb8 */
    s32 fbc;            /* 0xbc */
    s32 fc0;            /* 0xc0 */
    s32 fc4;            /* 0xc4 */
    char *fc8;          /* 0xc8 */
    s32 fcc;            /* 0xcc */
    s32 fd0;            /* 0xd0 */
    s32 fd4;            /* 0xd4 */
    s32 fd8;            /* 0xd8 */
    s32 fdc;            /* 0xdc */
    s32 fe0;            /* 0xe0 */
    s32 fe4;            /* 0xe4 */
    s32 fe8;            /* 0xe8 */
    s32 fec;            /* 0xec */
} Src_020a7264;

typedef struct {
    u8 pad0[8];
    char nick[0x1f];    /* 0x08 */
    char uniq[0x15];    /* 0x27 */
    char email[0x33];   /* 0x3c */
    char first[0x1f];   /* 0x6f */
    char last[0x1f];    /* 0x8e */
    char home[0x4f];    /* 0xad */
    s32 ffc;            /* 0xfc */
    char f100[0xb];     /* 0x100 */
    char f10b[5];       /* 0x10b */
    s32 f110;           /* 0x110 */
    s32 f114;           /* 0x114 */
    char f118[0x80];    /* 0x118 */
    s32 f198;           /* 0x198 */
    s32 f19c;           /* 0x19c */
    s32 f1a0;           /* 0x1a0 */
    s32 f1a4;           /* 0x1a4 */
    s32 f1a8;           /* 0x1a8 */
    char f1ac[0x34];    /* 0x1ac */
    s32 f1e0;           /* 0x1e0 */
    s32 f1e4;           /* 0x1e4 */
    s32 f1e8;           /* 0x1e8 */
    s32 f1ec;           /* 0x1ec */
    s32 f1f0;           /* 0x1f0 */
    s32 f1f4;           /* 0x1f4 */
    s32 f1f8;           /* 0x1f8 */
    s32 f1fc;           /* 0x1fc */
    s32 f200;           /* 0x200 */
} Dst_020a7264;

void func_020abc04(char *dst, const char *src, u32 n);

void func_020a7264(Src_020a7264 *s, Dst_020a7264 *d) {
    if (s->nick)
        func_020abc04(d->nick, s->nick, 0x1f);
    else
        d->nick[0] = '\0';
    if (s->uniq)
        func_020abc04(d->uniq, s->uniq, 0x15);
    else
        d->uniq[0] = '\0';
    if (s->email)
        func_020abc04(d->email, s->email, 0x33);
    else
        d->email[0] = '\0';
    if (s->first)
        func_020abc04(d->first, s->first, 0x1f);
    else
        d->first[0] = '\0';
    if (s->last)
        func_020abc04(d->last, s->last, 0x1f);
    else
        d->last[0] = '\0';
    if (s->home)
        func_020abc04(d->home, s->home, 0x4c);
    else
        d->home[0] = '\0';
    d->ffc = s->f18;
    func_020abc04(d->f100, s->f1c, 0xb);
    func_020abc04(d->f10b, s->f27, 3);
    d->f110 = s->f2c;
    d->f114 = s->f30;
    if (s->f34)
        func_020abc04(d->f118, s->f34, 0x80);
    else
        d->f118[0] = '\0';
    d->f198 = s->fb4;
    d->f19c = s->fb8;
    d->f1a0 = s->fbc;
    d->f1a4 = s->fc0;
    d->f1a8 = s->fc4;
    if (s->fc8)
        func_020abc04(d->f1ac, s->fc8, 0x33);
    else
        d->f1ac[0] = '\0';
    d->ffc = s->f18;
    d->f110 = s->f2c;
    d->f114 = s->f30;
    d->f198 = s->fb4;
    d->f19c = s->fb8;
    d->f1a0 = s->fbc;
    d->f1a4 = s->fc0;
    d->f1a8 = s->fc4;
    d->f1e0 = s->fcc;
    d->f1e4 = s->fd0;
    d->f1e8 = s->fd4;
    d->f1ec = s->fd8;
    d->f1f0 = s->fdc;
    d->f1f4 = s->fe0;
    d->f1f8 = s->fe4;
    d->f1fc = s->fe8;
    d->f200 = s->fec;
}

#pragma thumb reset
