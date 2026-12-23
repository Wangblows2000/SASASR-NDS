/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

void ModsFileStream_Close(u8 *p0) {
    ((s32 (*)())*(u32 *)((u8 *)*(u32 *)p0 + 0x14))(p0, *(u32 *)((u8 *)*(u32 *)p0 + 0x14));
}
