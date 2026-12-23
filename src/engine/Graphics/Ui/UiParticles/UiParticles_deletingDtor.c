/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 UiParticles_vtable[];
s32 UiObject_RemoveFromUpdateList();
s32 UiParticlePool_dtor();
s32 _ZdlPv();
s32 UiObject_dtorBase();

s32 UiParticles_deletingDtor(u8 *p0) {
    *(u32 *)p0 = (u32)UiParticles_vtable;
    UiObject_RemoveFromUpdateList(p0, UiParticles_vtable);
    s32 t0 = *(u32 *)((u8 *)p0 + 0x188);
    if (t0 != 0) {
        UiParticlePool_dtor(t0);
        _ZdlPv(t0);
    }
    UiObject_dtorBase(p0);
    _ZdlPv(p0);
    return (s32)p0;
}

#pragma thumb reset
