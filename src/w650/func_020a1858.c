#include <nitro/types.h>

#pragma thumb on

typedef struct UnkEnt_020a1858 {
    s32 type;           /* 0x00 */
    char *name;         /* 0x04 */
    void *buf;          /* 0x08 */
    s32 len;            /* 0x0c */
    char *val;          /* 0x10 */
    char *file;         /* 0x14 */
} UnkEnt_020a1858;

typedef struct UnkMem_020a1858 {
    UnkEnt_020a1858 *ent;   /* 0x00 */
    s32 pos;                /* 0x04 */
    s32 unk8;               /* 0x08 */
    u32 unkc;               /* 0x0c */
} UnkMem_020a1858;

typedef struct UnkPost_020a1858 {
    u8 pad0[0xc];
    s32 unkc;           /* 0x0c */
    s32 unk10;          /* 0x10 */
    s32 raw;            /* 0x14 */
} UnkPost_020a1858;

typedef struct UnkConn_020a1858 {
    u8 pad0[0x54];
    u8 send[0xc];               /* 0x54 */
    s32 unk60;                  /* 0x60 */
    s32 unk64;                  /* 0x64 */
    u8 pad68[0x160 - 0x68];
    UnkPost_020a1858 *post;     /* 0x160 */
    u8 pad164[0x194 - 0x164];
    s32 unk194;                 /* 0x194 */
} UnkConn_020a1858;

typedef struct UnkHdr_020a1858 {
    u8 flags;       /* 0x00 */
    u8 kind;        /* 0x01 */
    u16 zero;       /* 0x02 */
    u16 len1;       /* 0x04 */
    u16 len2;       /* 0x06 */
    u32 len3;       /* 0x08 */
} UnkHdr_020a1858;

extern const char data_0210fabc[];
extern const char data_0210fac4[];
extern const char data_0210fb04[];
extern const char data_0210fb08[];
extern const char data_0210fb10[];
extern const char data_0210fb38[];
extern const char data_0210fb64[];
extern const char data_0210fb94[];

u32 func_020e378c(const char *s);
char *func_020e37a0(char *d, const char *s);
void *__memcpy(void *d, const void *s, u32 n);
u32 func_0209eaa4(void *b);
s32 func_020d680c(char *buf, const char *fmt, ...);
s32 func_0209f230(UnkConn_020a1858 *c, const char *s, s32 n);
BOOL func_0209ec58(void *q, const char *s, s32 n);
BOOL func_0209ee60(UnkConn_020a1858 *c);
void func_0209ee4c(void *q);
s32 func_020a140c(UnkMem_020a1858 *m, UnkConn_020a1858 *c);
s32 func_020a1524(UnkMem_020a1858 *m, UnkConn_020a1858 *c);
s32 func_020a1610(UnkMem_020a1858 *m, UnkConn_020a1858 *c);
s32 func_020a1738(UnkMem_020a1858 *m, UnkConn_020a1858 *c);

#define HTONS(x) ((u16)((((u16)(x) >> 8) & 0xff) | (((u16)(x) << 8) & 0xff00)))
#define HTONL(x) ((((x) << 24) & 0xff000000) | ((((x) << 8) & 0xff0000) | ((((x) >> 24) & 0xff) | (((x) >> 8) & 0xff00))))

s32 func_020a1858(UnkMem_020a1858 *m, UnkConn_020a1858 *c, s32 a2, s32 a3) {
    char buf[0x800];
    UnkHdr_020a1858 hb;
    UnkHdr_020a1858 ha;

    s32 off = 0;
    s32 pad;
    if (m->pos == -1) {
        UnkPost_020a1858 *p;
        m->pos = off;
        p = c->post;
        if (p->unkc == 0 && p->unk10 == 0) {
            if (a2) func_020d680c(buf, data_0210fb04, m->ent->name);
            else func_020d680c(buf, data_0210fb08, m->ent->name);
        } else {
            UnkEnt_020a1858 *e = m->ent;
            if (e->type == 0) {
                func_020d680c(buf, data_0210fb64, a2 ? data_0210fb10 : data_0210fb38, e->name);
            } else if (e->type == 3) {
                if (p->raw != 0) {
                    off = 0;
                    hb.flags = 8;
                    if (a2) hb.flags |= 4;
                    if (a3) hb.flags |= 2;
                    hb.kind = 0x20;
                    hb.zero = 0;
                    hb.len1 = HTONS((s16)func_020e378c(data_0210fabc));
                    hb.len2 = HTONS((s16)func_020e378c(data_0210fac4));
                    hb.len3 = HTONL(func_0209eaa4(m->ent->buf));
                    __memcpy(buf, &hb, 12);
                    off += 12;
                    __memcpy(buf + off, data_0210fabc, 8);
                    off += func_020e378c(data_0210fabc);
                    pad = 4 - func_020e378c(data_0210fabc) % 4;
                    if (pad != 4) {
                        while (pad-- > 0) buf[off++] = 0;
                    }
                    __memcpy(buf + off, data_0210fac4, 0x2a);
                    off += func_020e378c(data_0210fac4);
                    pad = 4 - func_020e378c(data_0210fac4) % 4;
                    if (pad != 4) {
                        while (pad-- > 0) buf[off++] = 0;
                    }
                } else {
                    buf[0] = 0;
                }
            } else if (e->type == 1 || e->type == 2) {
                char *s2;
                u32 v;
                char *s3;
                if (e->type == 1) {
                    v = m->unkc;
                    s3 = (char *)e->len;
                    s2 = e->val;
                } else {
                    v = e->len;
                    s3 = e->val;
                    s2 = e->file;
                }
                if (p->raw != 0) {
                    const char *name;
                    const char *name2;
                    off = 0;
                    ha.flags = 8;
                    if (a2) ha.flags |= 4;
                    if (a3) ha.flags |= 2;
                    ha.kind = 0x10;
                    ha.zero = 0;
                    name = m->ent->name;
                    ha.len1 = HTONS((s16)func_020e378c(name));
                    ha.len2 = HTONS((s16)func_020e378c(s2));
                    ha.len3 = HTONL(v);
                    __memcpy(buf, &ha, 12);
                    off += 12;
                    func_020e37a0(buf + off, m->ent->name);
                    name2 = m->ent->name;
                    off += func_020e378c(name2);
                    pad = 4 - func_020e378c(name2) % 4;
                    if (pad != 4) {
                        while (pad-- > 0) buf[off++] = 0;
                    }
                    func_020e37a0(buf + off, s2);
                    off += func_020e378c(s2);
                    pad = 4 - func_020e378c(s2) % 4;
                    if (pad != 4) {
                        while (pad-- > 0) buf[off++] = 0;
                    }
                } else {
                    func_020d680c(buf, data_0210fb94, a2 ? data_0210fb10 : data_0210fb38, e->name, s3, s2);
                }
            }
        }
        /* The final reset call is written in both branches; the compiler tail-merges it. */
        if (c->unk194 == 0) {
            s32 r;
            if (off == 0) off = func_020e378c(buf);
            r = func_0209f230(c, buf, off);
            if (r == 0) return 0;
            if (r == 2) return 2;
            func_0209ee4c(c->send);
        } else {
            if (off == 0) off = func_020e378c(buf);
            if (!func_0209ec58(c->send, buf, off)) return 0;
            if (!func_0209ee60(c)) return 0;
            if (c->unk64 < c->unk60) return 2;
            func_0209ee4c(c->send);
        }
    }
    if (m->ent->type == 0) return func_020a140c(m, c);
    if (m->ent->type == 3) return func_020a1524(m, c);
    if (m->ent->type == 1) return func_020a1610(m, c);
    return func_020a1738(m, c);
}

#pragma thumb reset
