#include <nitro/types.h>

typedef struct {
    u32 type : 8;
    u32 src : 4;
    u32 dst : 4;
    u32 size : 16;
} UnkHdr_020472b8;

typedef struct {
    u16 f0;
    u16 f2;
    UnkHdr_020472b8 hdr;
} UnkMsg_020472b8;

typedef struct {
    u8 pad0[8];
    u32 f8;
    u16 fc;
} UnkParam_020472b8;

typedef struct {
    u8 pad0[4];
    void *f4;
    u8 pad8[4];
    u32 fc;
    u32 f10;
    u8 pad14[0x3194 - 0x14];
    u8 f3194[0x31a8 - 0x3194];
    u32 f31a8;
    u8 pad31ac[0x31b8 - 0x31ac];
    u32 f31b8;
    u8 pad31bc[0x31c8 - 0x31bc];
    u32 f31c8;
    UnkParam_020472b8 *f31cc;
    u8 f31d0;
    u8 f31d1;
    u8 f31d2;
    u8 f31d3;
    u8 f31d4;
    u8 pad31d5[3];
    u8 f31d8;
    u8 f31d9;
} UnkObj_020472b8;

void func_0204783c(UnkObj_020472b8 *o, BOOL a, u16 b);
s32 func_020434ac(UnkObj_020472b8 *o);
s32 func_020debf4(void *cb, UnkParam_020472b8 *p);
void func_02043608(UnkObj_020472b8 *o, s32 a);
s32 func_020decf0(void *cb);
void func_02040444(u32 q, s32 v);
void func_02047af0(UnkObj_020472b8 *o);
s32 func_020dfde8(void *cb, u8 a);
s32 func_020dfcc0(void *cb, u32 a, u32 b, u32 c, u16 d, u8 e);
BOOL func_02041f64(void *g);
UnkHdr_020472b8 *func_02043720(void *pool, u32 size);
void func_02043748(void *pool, UnkHdr_020472b8 *e);
u32 func_020de5c0(void);
void func_020d5208(const void *src, void *dst, u32 n);
s32 func_020df19c(void *cb, s32 a, void *b, u16 c, u32 d, s32 e, s32 f);
s32 func_020d83fc(void);
void func_020d8410(s32 s);
void func_02047a80(void);
void func_02047adc(void);
void func_02047ee0(void);
void func_02047f3c(void);
void func_02047ff8(void);

#pragma thumb on

#define SETERR_020472b8(o, r)              \
    if ((o)->f31a8 == 0) {                 \
        switch (r) {                       \
        case 0:                            \
        case 2:                            \
        case 5:                            \
        case 7:                            \
        case 9:                            \
        case 10:                           \
        case 11:                           \
        case 12:                           \
        case 13:                           \
        case 14:                           \
        case 15:                           \
            break;                         \
        default:                           \
            func_02040444((o)->fc, 0xf);   \
            (o)->f31a8 = (r);              \
            break;                         \
        }                                  \
    }

void func_020472b8(UnkObj_020472b8 *o, UnkMsg_020472b8 *m)
{
    s32 r;
    s32 s;
    u32 len;
    UnkHdr_020472b8 *e;
    u32 h;

    if (o->f31d4 != 0) {
        return;
    }
    switch (m->f2) {
    case 0:
        func_0204783c(o, ((u8 *)m)[4] != 0 ? TRUE : FALSE, ((u8 *)m)[5]);
        break;
    case 1:
        if (func_020434ac(o) == 10) {
            o->f10 = 5;
            func_020debf4(func_02047a80, o->f31cc);
            func_02043608(o, 1);
            r = func_020decf0(func_02047adc);
            if (r != 2) {
                SETERR_020472b8(o, r);
                o->f10 = 9;
                func_02047af0(o);
            }
        }
        break;
    case 2:
        func_02047af0(o);
        break;
    case 3:
        o->f31d3 = 0;
        if (func_020dfde8(func_02047ee0, *(volatile u8 *)&o->f31d3) == 2) {
            func_02043608(o, 1);
        }
        break;
    case 4:
        o->f31d3 = 1;
        if (func_020dfde8(func_02047ee0, *(volatile u8 *)&o->f31d3) == 2) {
            func_02043608(o, 1);
        }
        break;
    case 5:
        if (o->f31d2 != 0 && o->f31d1 == 0) {
            u8 fl = *(volatile u8 *)&o->f31d3;
            if (func_020dfcc0(func_02047f3c, o->f31c8, 0x70, o->f31cc->f8, o->f31cc->fc, fl) == 2) {
                o->f31d1 = 1;
                o->f31d0 = 0;
            }
        }
        break;
    case 6:
        o->f31d9 = ((u8 *)m)[4];
        o->f31d8 = 1;
        break;
    case 7:
        len = m->f0;
        if (func_02041f64(o->f4)) {
            e = func_02043720(o->f3194, len + 4);
            e->type = 0x37;
            e->size = len + 4;
            e->src = 0;
            e->dst = func_020de5c0();
            func_020d5208(&m->hdr, e + 1, len);
            r = func_020df19c(func_02047ff8, 0, e, e->size, func_020de5c0(), 0xc, 1);
            if (r != 2) {
                func_02043748(o->f3194, e);
                SETERR_020472b8(o, r);
            }
        }
        break;
    case 8:
        if (func_02041f64(o->f4)) {
            e = func_02043720(o->f3194, m->hdr.size);
            func_020d5208(&m->hdr, e, m->hdr.size);
            s = func_020d83fc();
            o->f31b8++;
            func_020d8410(s);
            { h = *(u32 *)&m->hdr; r = func_020df19c(func_02047ff8, 0, e, (u16)(h >> 16), (u16)((h << 16) >> 28), 4, 0); }
            if (r != 2) {
                func_02043748(o->f3194, e);
                SETERR_020472b8(o, r);
                s = func_020d83fc();
                o->f31b8--;
                func_020d8410(s);
            }
        }
        break;
    case 9:
        if (func_02041f64(o->f4)) {
            e = func_02043720(o->f3194, m->hdr.size);
            func_020d5208(&m->hdr, e, m->hdr.size);
            { h = *(u32 *)&m->hdr; r = func_020df19c(func_02047ff8, 0, e, (u16)(h >> 16), (u16)((h << 16) >> 28), 0xc, 1); }
            if (r != 2) {
                func_02043748(o->f3194, e);
                SETERR_020472b8(o, r);
            }
        }
        break;
    }
}

#pragma thumb reset
