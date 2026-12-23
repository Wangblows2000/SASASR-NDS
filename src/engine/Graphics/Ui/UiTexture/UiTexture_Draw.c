// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>
struct UnkObj_02066a2c {
    W20_VTABLE
    u8 pad4[0x2c];
    u8 f30[0xcc - 0x30];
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
    UnkObj_02066a2c *fd8;
    u8 paddc[0x122 - 0xdc];
    u16 f122;
    u8 f124[4];
};
extern "C" BOOL UiGroup_IsShownByAnim(UnkObj_02066a2c *o);
extern "C" void UiDevice_CallDisplayList(u8 *p, u16 n, s32 v);
extern "C" void UiRenderer_DrawTexture(u8 *p, UnkObj_02066a2c *a, UnkObj_02066a2c *o, u8 *q, u16 *n);
#pragma thumb on
extern "C" BOOL UiTexture_Draw(UnkObj_02066a2c *o) {
    if (o->fd8 != 0) {
        if (!o->fd8->b0) {
            return FALSE;
        }
        if (!UiGroup_IsShownByAnim(o->fd8)) {
            return FALSE;
        }
    }
    if (o->b0 && o->fcc != 0) {
        if (!o->b4 && o->f122 != 0) {
            UiDevice_CallDisplayList(o->f124, o->f122, o->v32());
        } else {
            UiRenderer_DrawTexture(o->f30, o->fd8, o, o->f124, &o->f122);
        }
        o->b4 = 0;
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
