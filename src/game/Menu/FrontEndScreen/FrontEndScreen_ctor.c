/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Screen_ctor();
extern u8 FrontEndScreen_vtable[];

s32 FrontEndScreen_ctor(u8 *p0) {
    Screen_ctor();
    *(u32 *)p0 = (u32)FrontEndScreen_vtable;
    return (s32)p0;
}

#pragma thumb reset
