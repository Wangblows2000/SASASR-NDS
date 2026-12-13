// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

typedef struct {
    u8 pad0[0xa];
    u16 fa;
    u16 fc;
    s16 fe;
    s16 f10;
    s16 f12;
    s16 f14;
} UnkGlyph_02066654;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
} UnkFont_02066654;

typedef struct {
    u8 pad0[0x14];
    UnkFont_02066654 *f14;
    u16 *f18;
    u8 pad1c[0x28 - 0x1c];
    u16 f28;
    u8 pad2a[0x38 - 0x2a];
    s32 f38;
    s32 f3c;
    s32 f40;
} UnkRec_02066654;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
} UnkXform_02066654;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    s32 w;
} UnkVec_02066654;

typedef struct {
    s32 a[2];
} UnkPt_02066654;

typedef struct {
    UnkPt_02066654 mx;
    UnkPt_02066654 mn;
} UnkBox_02066654;

typedef struct {
    s32 v[8];
    u8 f20;
    u8 pad21;
    s16 f22;
} UnkOut_02066654;

typedef struct {
    u16 *p;
} UnkStr_02066654;

struct UnkSrc_02066654 {
    W20_VTABLE
};

struct UnkObj_02066654 {
    W20_VTABLE
    u8 pad4[0x30 - 4];
    UnkXform_02066654 f30;
    u8 pad[0xce - 0x30 - sizeof(UnkXform_02066654)];
    u8 b0 : 1;
    u8 b1 : 7;
    u8 padcf;
    u8 padd0[8];
    u8 *fd8;
    u8 paddc[0x11c - 0xdc];
    UnkSrc_02066654 *f11c;
    UnkRec_02066654 *f120;
};

extern u16 data_02118c8c[];
extern UnkPt_02066654 data_020fa960;
extern u8 data_02118bd4[];

extern "C" void func_02066130(u16 *dst, u16 *src);
extern "C" void func_02067c40(s32 *m, UnkXform_02066654 *x, s32 w, s32 h);
extern "C" s32 func_020668cc(s32 a, s32 b);
extern "C" void func_0206107c(s32 *a, s32 *b, u8 *c);
extern "C" void func_02061120(UnkVec_02066654 *a, s32 *m, UnkVec_02066654 *b);
extern "C" void func_020e9594(void *p, u32 n);
extern "C" u32 func_02068548(u16 *s);
extern "C" s32 func_02061500(void *ctx, UnkFont_02066654 *f, u16 *s);
extern "C" UnkGlyph_02066654 *func_02061430(void *ctx, UnkFont_02066654 *f, u16 c);
extern "C" s32 func_020614bc(void *ctx, UnkFont_02066654 *f, u16 a, u16 b);

#pragma thumb on
#pragma always_inline on
static inline void Copy_02066654(UnkPt_02066654 *d, const UnkPt_02066654 *s) {
    *d = *s;
}


static inline void SetOut_02066654(UnkOut_02066654 *out, UnkPt_02066654 *mn, UnkPt_02066654 *mx) {
    out->v[0] = mn->a[0];
    out->v[1] = mn->a[1];
    out->v[4] = mx->a[0];
    out->v[5] = mx->a[1];
    out->v[2] = mx->a[0];
    out->v[3] = *(volatile s32 *)&mn->a[1];
    out->v[6] = *(volatile s32 *)&mn->a[0];
    out->v[7] = mx->a[1];
}

extern "C" void func_02066654(UnkObj_02066654 *o, UnkOut_02066654 *out) {
    u16 buf[0x200];
    s32 m[12];
    UnkVec_02066654 v[4];
    UnkStr_02066654 str;
    UnkPt_02066654 mn;
    UnkPt_02066654 mx;
    UnkXform_02066654 *xf;
    UnkFont_02066654 *font;
    s32 y;
    u16 *p;
    if (o->f11c != 0) {
        str.p = buf;
        o->f11c->v00(&str);
        func_02066130(data_02118c8c, str.p);
    } else {
        func_02066130(data_02118c8c, o->f120->f18);
    }
    xf = &o->f30;
    func_02067c40(m, xf, o->f120->f3c, o->f120->f40);
    m[0] = func_020668cc(m[0], xf->f14);
    m[1] = func_020668cc(m[1], xf->f14);
    m[3] = func_020668cc(m[3], xf->f18);
    m[4] = func_020668cc(m[4], xf->f18);
    if (o->fd8 != 0) {
        func_0206107c(m, m, o->fd8 + 0x124);
    }
    p = data_02118c8c;
    font = o->f120->f14;
    y = -o->f120->f40;
    Copy_02066654(&mn, &data_020fa960);
    func_020e9594(&mx, 8);
    if (font != 0 && p != 0) {
        if (*p == 0) {
            return;
        }
        while (*p != 0) {
            u32 n = func_02068548(p);
            s32 x;
            u32 i;
            UnkGlyph_02066654 *g;
            u32 j;
            s32 yy;
            UnkRec_02066654 *rec = o->f120;
            x = -rec->f3c << 8;
            switch (rec->f28) {
            case 1:
                x -= func_02061500(data_02118bd4, font, p) / 2;
                break;
            case 2:
                x -= func_02061500(data_02118bd4, font, p);
                break;
            }
            i = 0;
            yy = y << 12;
            for (; i < n; i++, p++) {
                g = func_02061430(data_02118bd4, font, *p);
                if (g != 0) {
                    if (g->f14 != 0) {
                        s32 xx = x;
                        s32 x0;
                        s32 x1;
                        s32 y0;
                        s32 h;
                        if (i != 0) {
                            xx = x + func_020614bc(data_02118bd4, font, p[-1], p[0]);
                        }
                        x0 = (xx + g->fe) << 12;
                        h = g->fc << 12;
                        y0 = yy + (-g->f12 << 12);
                        x1 = x0 + (g->fa << 12);
                        v[0].x = x0;
                        v[0].y = y0;
                        v[0].z = 0x1000;
                        v[0].w = 0x1000;
                        v[1].x = x1;
                        v[1].y = y0;
                        v[1].z = 0x1000;
                        v[1].w = 0x1000;
                        v[2].x = x1;
                        v[2].y = y0 + h;
                        v[2].z = 0x1000;
                        v[2].w = 0x1000;
                        v[3].x = x0;
                        v[3].y = y0 + h;
                        v[3].z = 0x1000;
                        v[3].w = 0x1000;
                        for (j = 0; j < 4; j++) {
                            func_02061120(&v[j], m, &v[j]);
                            v[j].x >>= 12;
                            v[j].y >>= 12;
                            if (v[j].x < mn.a[0]) {
                                mn.a[0] = v[j].x;
                            }
                            if (v[j].y < mn.a[1]) {
                                mn.a[1] = v[j].y;
                            }
                            if (v[j].x > mx.a[0]) {
                                mx.a[0] = v[j].x;
                            }
                            if (v[j].y > mx.a[1]) {
                                mx.a[1] = v[j].y;
                            }
                        }
                    }
                    x += g->f10;
                }
            }
            if (*p != 0) {
                p++;
            }
            y += font->f14;
        }
    }
    SetOut_02066654(out, &mn, &mx);
    out->f20 = o->b0;
    out->f22 = o->f120->f38;
}

#pragma thumb reset
