/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 _Znwm();
s32 Entity_ctor();
extern u8 MissionEndMarker_vtable[];
s32 MinimapItem_ctor();

s32 MissionEndMarker_Create(void) {
    s32 t0 = _Znwm(0x84);
    if (t0 != 0) {
        Entity_ctor();
        *(u32 *)t0 = (u32)MissionEndMarker_vtable;
        MinimapItem_ctor((t0 + 0x50));
    }
    return t0;
}

#pragma thumb reset
