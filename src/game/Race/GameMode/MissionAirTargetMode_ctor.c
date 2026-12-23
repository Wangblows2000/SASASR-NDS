#include <nitro/types.h>
#pragma thumb on
extern u8 MissionMode_vtable[];
extern u8 MissionAirTargetMode_vtable[];
void MinimapItem_ctor(void *);
void MinimapItem_dtor(void *);
void __cxa_vec_ctor(void *, s32, s32, void (*)(void *), void (*)(void *));
u8 *MissionAirTargetMode_ctor(u8 *p0) {
    *(u32 *)p0 = (u32)MissionMode_vtable;
    *(u32 *)(p0 + 0x8) = 0;
    *(u32 *)(p0 + 0x208) = 0;
    *(u8 *)(p0 + 0x210) = 0;
    *(u32 *)(p0 + 0x20c) = 0;
    *(u8 *)(p0 + 0x211) = 0;
    *(u8 *)(p0 + 0x212) = 0;
    *(u32 *)p0 = (u32)MissionAirTargetMode_vtable;
    __cxa_vec_ctor(p0 + 0x220, 3, 0x14, MinimapItem_ctor, MinimapItem_dtor);
    return p0;
}
#pragma thumb reset
