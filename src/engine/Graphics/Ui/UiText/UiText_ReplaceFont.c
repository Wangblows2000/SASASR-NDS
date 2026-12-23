// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>
typedef struct {
    u32 key;
    u16 f4;
    u16 f6;
    u32 f8;
    u32 fc;
} UnkEnt_02066374;
typedef struct {
    u32 key;
    u8 pad4[0x10];
    UnkEnt_02066374 *f14;
} UnkRec_02066374;
struct UnkObj_02066374 {
    W20_VTABLE
    u8 pad4[0x11c];
    UnkRec_02066374 *f120;
};
extern "C" UnkEnt_02066374 *UiFontList_FindFont(void *b, u32 key);
extern u8 gUiFonts[];
#pragma thumb on
extern "C" void UiText_ReplaceFont(UnkObj_02066374 *o, u32 key, u32 nkey) {
    if (o->f120->key == key) {
        UnkEnt_02066374 *cur = o->f120->f14;
        UnkEnt_02066374 *e = UiFontList_FindFont(gUiFonts, nkey);
        if (cur == 0) {
            o->f120->key = nkey;
            o->f120->f14 = e;
        } else if (e != 0) {
            cur->f4 = e->f4;
            cur->f8 = e->f8;
            cur->f6 = e->f6;
            cur->fc = e->fc;
        }
        o->v34();
    }
}
#pragma thumb reset
