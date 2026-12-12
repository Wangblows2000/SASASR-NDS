#include <nitro/types.h>
#include <w15/var.h>

typedef struct {
    u8 b[0x14];
} UnkName_020516d0;

typedef struct {
    UnkName_020516d0 n;
    u16 term;
} UnkBuf_020516d0;

typedef struct {
    u8 pad0[8];
    char *f8;
} UnkDst_020516d0;

typedef struct {
    s32 f0;
    s32 f4;
} UnkPkt_020516d0;

typedef struct {
    u8 pad0[8];
    u8 *type;
    UnkPkt_020516d0 *pkt;
} UnkArg_020516d0;

extern u8 *data_027e0064;
extern void *data_027e018c;
extern void *data_02114d7c;
extern char data_0210883c[];
extern char data_021086a8[];
void func_0206c1e8(s32, u8);
void *func_02042ed0(void *);
typedef struct {
    u16 id;
    UnkName_020516d0 n;
} UnkEnt_020516d0;
UnkEnt_020516d0 *func_02040dfc(void *, u16);
u16 *func_020208c4(void *);
u32 func_020e378c(const char *);
u32 func_02060de8(const char *, u32, u32);
const char *func_0204f354(u16 *, u32);
s32 func_020d680c(char *dst, const char *fmt, ...);

#pragma thumb on
static inline void CopyName(UnkBuf_020516d0 *d, UnkEnt_020516d0 *e) {
    u8 *dd = (u8 *)d;
    u8 *ss = (u8 *)&e->n;
    u32 k = 0x14;
    do {
        *dd++ = *ss++;
    } while (--k);
    d->term = 0;
}

static inline void Get(u32 *d, u32 x) { *d = x; }
static inline void VarInit(UnkVar_w15 *v, s32 a, u8 b) {
    v->a = a;
    v->b = b;
    func_0206c1e8(a, b);
}

void func_020516d0(void *unused, UnkArg_020516d0 *arg) {
    UnkBuf_020516d0 name;
    UnkVar_w15 v;
    UnkDst_020516d0 *dst;
    const char *s;

    VarInit(&v, arg->pkt->f0, *arg->type);
    Get((u32 *)&dst, v.a);
    if (arg->pkt->f4 == 0) {
        s = (const char *)(data_027e0064 + 0x10 + data_027e0064[0x1484] * 0x18);
    } else {
        u16 *n = NULL;
        if (func_02042ed0(data_027e018c) != 0) {
            UnkEnt_020516d0 *p = func_02040dfc(func_02042ed0(data_027e018c), (u16)arg->pkt->f4);
            if (p != NULL) {
                CopyName(&name, p);
                n = (u16 *)&name;
            }
        } else {
            n = func_020208c4(data_02114d7c);
        }
        s = func_0204f354(n, func_02060de8(data_0210883c, func_020e378c(data_0210883c), 0x04c11db7));
    }
    if (s != NULL) {
        func_020d680c(dst->f8, data_021086a8, s);
    } else {
        dst->f8[0] = 0;
    }
    func_0206c784(&v);
}
#pragma thumb reset
