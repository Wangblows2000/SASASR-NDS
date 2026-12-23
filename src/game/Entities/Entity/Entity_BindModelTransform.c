/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

void Entity_BindModelTransform(u8 *p0) {
    *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x40) + 0x20) = (u32)((u8 *)p0 + 0x4);
    *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x40) + 0x24) = (u32)((u8 *)p0 + 0x10);
    *(u32 *)((u8 *)*(u32 *)((u8 *)p0 + 0x40) + 0x28) = (u32)((u8 *)p0 + 0x34);
}

#pragma thumb reset
