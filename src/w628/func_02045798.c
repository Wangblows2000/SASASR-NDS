#include <nitro/types.h>

typedef struct {
    u32 type : 8;
    u32 a : 4;
    u32 b : 4;
    u32 size : 16;
} UnkHdr_02045798;

typedef struct {
    UnkHdr_02045798 hdr;
    u8 data[1];
} UnkPkt_02045798;

typedef struct {
    u16 len;
    u16 type;
    UnkPkt_02045798 pkt;
} UnkEvt_02045798;

typedef struct {
    u8 pad0[4];
    void *f4;
    u8 pad8[4];
    u32 fc;
    u32 f10;
    u8 pad14[0x3194 - 0x14];
    u8 heap[0x31a8 - 0x3194];
    u32 f31a8;
    u8 pad31ac[0x322c - 0x31ac];
    u8 f322c;
    u8 pad322d[3];
    u8 buf[16][0xc8];
    u8 *bufp[16];
    u32 f3ef0;
    u8 pad3ef4[0x3f04 - 0x3ef4];
    u32 f3f04;
    s32 f3f08;
    u8 pad3f0c[0x3f12 - 0x3f0c];
    u8 f3f12;
    u8 f3f13;
    u8 f3f14;
    u8 pad3f15[3];
    u8 f3f18;
} UnkObj_02045798;

BOOL func_02045c98(UnkObj_02045798 *o);
u16 func_020de874(void);
void func_020d86f4(void);
void func_02045df8(UnkObj_02045798 *o, s32 wait);
void func_020d50b8(u32 v, void *dst, u32 size);
void func_02046d10(UnkObj_02045798 *o);
void func_020462b8(UnkObj_02045798 *o, u32 a);
s32 func_020deea4(void (*cb)(void), s32 a);
void func_02046048(void);
void func_020465a0(void);
void func_02041254(s32 a);
void func_02040444(u32 q, s32 v);
void func_02043608(UnkObj_02045798 *o, s32 a);
void func_020421b8(void *p);
BOOL func_02041f64(void *p);
UnkPkt_02045798 *func_02043720(void *heap, u32 size);
void func_02043748(void *heap, void *ptr);
s32 func_02041fa4(void *p);
void func_020d5208(const void *src, void *dst, u32 n);
u16 func_020de5c0(void);
s32 func_020df19c(void (*cb)(void), s32 a, void *buf, u16 size, u16 mask, u16 port, u16 flag);
u32 func_020d83fc(void);
void func_020d8410(u32 e);

#pragma thumb on
static inline BOOL IsMode2_02045798(void) {
    return *(vu16 *)0x02fffc40 == 2 ? TRUE : FALSE;
}

static inline void Reset_02045798(UnkObj_02045798 *o) {
    u32 i;
    o->f3f12 = 0;
    o->f3f13 = 0;
    o->f3f18 = 1;
    o->f3f13 = 0;
    func_020d50b8(0, o->buf, sizeof(o->buf));
    for (i = 0; i < 16; i++) {
        o->bufp[i] = o->buf[i];
    }
    o->f3ef0 = 0;
    o->f322c = 1;
    o->f10 = 2;
    func_02046d10(o);
}

static inline void Error_02045798(UnkObj_02045798 *o, s32 r) {
    switch (r) {
    case 0:
    case 2:
    case 5:
    case 7:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    default:
        if (IsMode2_02045798()) {
            func_02041254(0);
        }
        func_02040444(o->fc, 0xf);
        o->f31a8 = r;
        break;
    }
}

void func_02045798(UnkObj_02045798 *o, const UnkEvt_02045798 *e) {
    s32 r;
    u16 st;
    u32 len;
    UnkPkt_02045798 *p;
    u32 ie;

    if (o->f3f14 != 0) {
        return;
    }
    switch (e->type) {
    case 0:
        if (!func_02045c98(o)) {
            break;
        }
        st = func_020de874();
        if (st == 0x8000) {
            func_020d86f4();
        }
        if (st == 0) {
            o->f10 = 9;
            func_02045df8(o, 1);
            return;
        }
        Reset_02045798(o);
        return;
    case 1:
        func_02045df8(o, 1);
        return;
    case 2:
        Reset_02045798(o);
        return;
    case 3:
        func_020462b8(o, *(u32 *)&e->pkt);
        return;
    case 4:
        o->f10 = 8;
        r = func_020deea4(func_02046048, 0);
        if (r != 2) {
            if (o->f31a8 == 0) {
                Error_02045798(o, r);
            }
            func_02045df8(o, 1);
        } else {
            func_02043608(o, 1);
            Reset_02045798(o);
        }
        func_020421b8(o->f4);
        return;
    case 5:
        len = e->len;
        if (!func_02041f64(o->f4)) {
            return;
        }
        p = func_02043720(o->heap, len + 4);
        p->hdr.type = 0x37;
        p->hdr.size = len + 4;
        p->hdr.a = o->f3f04;
        p->hdr.b = func_02041fa4(o->f4);
        func_020d5208(&e->pkt, p->data, len);
        r = func_020df19c(func_020465a0, 0, p, p->hdr.size, func_020de5c0(), 0xc, 1);
        if (r == 2) {
            return;
        }
        func_02043748(o->heap, p);
        if (o->f31a8 == 0) {
            switch (r) {
            case 0:
            case 2:
            case 5:
            case 7:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
            case 15:
                break;
            default:
                if (IsMode2_02045798()) {
                    func_02041254(0);
                }
                func_02040444(o->fc, 0xf);
                o->f31a8 = r;
                return;
            }
            break;
        }
        return;
    case 6:
        break;
    default:
        break;
    case 7:
        if (!func_02041f64(o->f4)) {
            return;
        }
        p = func_02043720(o->heap, e->pkt.hdr.size);
        func_020d5208(&e->pkt, p, e->pkt.hdr.size);
        ie = func_020d83fc();
        o->f3f08++;
        func_020d8410(ie);
        r = func_020df19c(func_020465a0, 0, p, e->pkt.hdr.size, func_020de5c0(), 4, 0);
        if (r == 2) {
            return;
        }
        func_02043748(o->heap, p);
        if (o->f31a8 == 0) {
            Error_02045798(o, r);
        }
        ie = func_020d83fc();
        o->f3f08--;
        func_020d8410(ie);
        return;
    case 8:
        if (!func_02041f64(o->f4)) {
            return;
        }
        p = func_02043720(o->heap, e->pkt.hdr.size);
        func_020d5208(&e->pkt, p, e->pkt.hdr.size);
        r = func_020df19c(func_020465a0, 0, p, e->pkt.hdr.size, func_020de5c0(), 0xc, 1);
        if (r == 2) {
            return;
        }
        func_02043748(o->heap, p);
        if (o->f31a8 == 0) {
            Error_02045798(o, r);
        }
        return;
    }
}
#pragma thumb reset
