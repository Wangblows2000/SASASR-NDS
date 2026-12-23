// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>
struct UnkBuf_02066408 {
    char *p;
    char buf[0x400];
};
struct UnkSrc_02066408 {
    virtual void Get(UnkBuf_02066408 *b);
};
typedef struct {
    u8 pad0[0x18];
    char *f18;
} UnkRec_02066408;
struct UnkObj_02066408 {
    W20_VTABLE
    u8 pad4[0xcc - 4];
    u16 fcc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    u8 b3 : 1;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 2;
    u8 padcf;
    u8 padd0[8];
    UnkObj_02066408 *fd8;
    u8 paddc[0x11c - 0xdc];
    UnkSrc_02066408 *f11c;
    UnkRec_02066408 *f120;
    u8 f124[0x3c4 - 0x124];
    u16 f3c4;
    u8 pad3c6[2];
    u32 f3c8;
};
extern "C" BOOL UiGroup_IsShownByAnim(UnkObj_02066408 *o);
extern "C" u32 UiText_HashString(char *s);
extern "C" void UiDevice_CallDisplayList(u8 *p, u16 n, s32 v);
extern "C" void UiRenderer_DrawText(u8 *p, UnkObj_02066408 *a, UnkRec_02066408 *b, UnkSrc_02066408 *c, UnkObj_02066408 *o, u8 *d, u16 *e);
#pragma thumb on
extern "C" BOOL UiText_Draw(UnkObj_02066408 *o) {
    if (o->fd8 != 0) {
        if (!o->fd8->b0) {
            return FALSE;
        }
        if (!UiGroup_IsShownByAnim(o->fd8)) {
            return FALSE;
        }
    }
    if (!o->b0) {
        return FALSE;
    }
    if (o->fcc != 0) {
        if (o->f11c == 0 && o->f120->f18 == 0) {
            return FALSE;
        }
        {
            UnkBuf_02066408 s;
            UnkSrc_02066408 *saved = 0;
            char *savedStr;
            u32 t;
            s.buf[0] = 0;
            s.p = 0;
            if (o->f11c == 0 && o->f120->f18 == 0) {
                return FALSE;
            }
            if (o->f11c != 0) {
                savedStr = o->f120->f18;
                saved = o->f11c;
                s.p = s.buf;
                o->f11c->Get(&s);
                o->f11c = 0;
                o->f120->f18 = s.p;
                t = UiText_HashString(s.p);
                if (t != o->f3c8) {
                    o->b4 = 1;
                }
                o->f3c8 = t;
            }
            if (!o->b4 && o->f3c4 != 0) {
                UiDevice_CallDisplayList(o->f124, o->f3c4, o->v32());
            } else {
                UiRenderer_DrawText((u8 *)o + 0x30, o->fd8, o->f120, o->f11c, o, o->f124, &o->f3c4);
            }
            if (saved != 0) {
                o->f11c = saved;
                o->f120->f18 = savedStr;
            }
            o->b4 = 0;
            return TRUE;
        }
    }
    return FALSE;
}
#pragma thumb reset
