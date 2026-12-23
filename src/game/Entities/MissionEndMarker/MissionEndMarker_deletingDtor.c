/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 MissionEndMarker_vtable[];
s32 MinimapItem_dtor();
s32 Entity_dtorBase();
s32 _ZdlPv();

s32 MissionEndMarker_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)MissionEndMarker_vtable;
    s32 t0 = *(u32 *)((u8 *)p0 + 0x40);
    if (t0 != 0) {
        ((s32 (*)())*(u32 *)((u8 *)*(u32 *)t0 + 0x4))(t0, *(u32 *)((u8 *)*(u32 *)t0 + 0x4));
    }
    *(u32 *)((u8 *)p0 + 0x40) = 0;
    MinimapItem_dtor(((u8 *)p0 + 0x50));
    Entity_dtorBase(p0);
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset
