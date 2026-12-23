/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

void ModsDecoder_ctor(u8 *p0) {
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x5c) = 0;
    *(u32 *)((u8 *)p0 + 0x60) = 0;
    *(u32 *)((u8 *)p0 + 0x68) = 0;
    *(u32 *)((u8 *)p0 + 0x6c) = 0;
    *(u32 *)((u8 *)p0 + 0x70) = 0;
    *(u32 *)((u8 *)p0 + 0x74) = 0;
    *(u32 *)((u8 *)p0 + 0x64) = 0;
    *(u32 *)((u8 *)p0 + 0x58) = 0;
    *(u32 *)((u8 *)p0 + 0x94) = 0;
}
