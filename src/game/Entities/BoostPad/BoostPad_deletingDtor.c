/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 BoostPad_vtable[];
extern u8 sBoostPadTexAnim[];
extern u8 gAssetCache[];
s32 AssetCache_Release();
s32 Entity_dtorBase();
s32 _ZdlPv();

s32 BoostPad_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)BoostPad_vtable;
    s32 t0 = *(u32 *)sBoostPadTexAnim;
    if (t0 != 0) {
        if (*(u8 *)((u8 *)p0 + 0x58) != 0) {
            if (t0 != 0) {
                AssetCache_Release(*(u32 *)gAssetCache, t0);
            }
            *(u32 *)sBoostPadTexAnim = 0;
        }
    }
    s32 t1 = *(u32 *)((u8 *)p0 + 0x40);
    if (t1 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t1 + 0x4))(t1, *(u32 *)((u8 *)*(u32 *)t1 + 0x4));
    }
    *(u32 *)((u8 *)p0 + 0x40) = 0;
    Entity_dtorBase(p0);
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset
