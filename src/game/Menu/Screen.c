#include <nitro/types.h>
#include "game/Menu/Screen.h"

#pragma thumb on

void Screen_ctor(u8 *p0) {
    *(u32 *)p0 = (u32)Screen_vtable;
}

void Screen_dtor(void) {
}

s32 _ZdlPv();

s32 Screen_deletingDtor(s32 p0) {
    _ZdlPv(p0);
    return (s32)p0;
}

void Screen_dtorBase(void) {
}

#pragma thumb reset

