// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma always_inline on
struct UnkPt_020625d4 {
    s32 x;
    s32 y;
};

struct UnkQuad_020625d4 {
    UnkPt_020625d4 p0;
    UnkPt_020625d4 p1;
    UnkPt_020625d4 p2;
    UnkPt_020625d4 p3;
    u8 f20;
    u16 f22;
};

typedef struct {
    u8 pad0[4];
    u32 f4;
} UnkType_020625d4;

typedef struct {
    u8 pad0[0x1c];
    u32 f1c;
} UnkList_020625d4;

struct UnkObj_020625d4 {
    W20_VTABLE
    u8 pad4[0xce - 4];
    u8 b0 : 1;
    u8 b1 : 7;
    u8 padcf;
    UnkType_020625d4 *fd0;
    u8 padd4[0xf8 - 0xd4];
    UnkQuad_020625d4 ff8;
    UnkList_020625d4 *f11c;
    UnkObj_020625d4 **f120;
};

#pragma thumb on

static inline void Min_020625d4(s32 &a, const s32 &b) {
    if (a > b) {
        a = b;
    }
}

static inline void Max_020625d4(s32 &a, const s32 &b) {
    if (a < b) {
        a = b;
    }
}

extern "C" void UiGroup_GetBounds(UnkObj_020625d4 *o, UnkQuad_020625d4 *out) {
    BOOL found;
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
    s32 x2;
    s32 y2;
    s32 x3;
    s32 y3;
    u32 i;
    UnkObj_020625d4 *e;
    UnkQuad_020625d4 q;
    /* 999999.0 in fx32 overflows, so the initial min/max have swapped signs. */
    x0 = (s32)0xf423f000;
    y0 = (s32)0xf423f000;
    x1 = 0x0bdc1000;
    y1 = (s32)0xf423f000;
    x2 = 0x0bdc1000;
    y2 = 0x0bdc1000;
    x3 = (s32)0xf423f000;
    y3 = 0x0bdc1000;
    found = FALSE;
    for (i = 0; i < o->f11c->f1c; i++) {
        e = o->f120[i];
        if (e != NULL && e->b0 && e->fd0->f4 != 0x4247534d && e->fd0->f4 != 0x54524150) {
            e->v46(&e->ff8);
            q = e->ff8;
            if (q.f20 != 0) {
                found = TRUE;
                Min_020625d4(x0, q.p0.x);
                Max_020625d4(x1, q.p1.x);
                Max_020625d4(x2, q.p2.x);
                Min_020625d4(x3, q.p3.x);
                Min_020625d4(y0, q.p0.y);
                Min_020625d4(y1, q.p1.y);
                Max_020625d4(y2, q.p2.y);
                Max_020625d4(y3, q.p3.y);
            }
        }
    }
    if (found) {
        out->p0.x = x0;
        out->p1.x = x1;
        out->p2.x = x2;
        out->p3.x = x3;
        out->p0.y = y0;
        out->p1.y = y1;
        out->p2.y = y2;
        out->p3.y = y3;
        out->f20 = o->b0;
        out->f22 = o->v32();
    } else {
        out->p0.x = -1;
        out->p0.y = -1;
        out->p1.x = -1;
        out->p1.y = -1;
        out->p2.x = -1;
        out->p2.y = -1;
        out->p3.x = -1;
        out->p3.y = -1;
        out->f20 = 0;
    }
}
#pragma thumb reset
