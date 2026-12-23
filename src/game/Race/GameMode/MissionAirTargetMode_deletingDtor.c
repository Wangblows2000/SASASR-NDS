#include <nitro/types.h>
#pragma thumb on
extern u8 MissionAirTargetMode_vtable[];
extern void *gMinimap;
void Minimap_RemoveItem(void *, void *);
void MinimapItem_dtor(void *);
void __cxa_vec_cleanup(void *, s32, s32, void (*)(void *));
void _ZdlPv(void *);
u8 *MissionAirTargetMode_deletingDtor(u8 *p) {
    *(u32 *)p = (u32)MissionAirTargetMode_vtable;
    if (gMinimap != NULL) {
        s32 n = *(s32 *)(p + 0xc);
        s32 i;
        if (n > 3) n = 3;
        for (i = 0; i < n; i++) {
            Minimap_RemoveItem(gMinimap, p + 0x220 + i * 0x14);
        }
    }
    __cxa_vec_cleanup(p + 0x220, 3, 0x14, MinimapItem_dtor);
    _ZdlPv(p);
    return p;
}
#pragma thumb reset
