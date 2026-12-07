/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_02000b64();
extern u8 data_02129724[];

void func_020bebf0(s32 p0) {
    func_02000b64(0x2000c54);
    s32 t0 = *(u32 *)(*(u32 *)((u8 *)data_02129724 + 0x4) + 0xa4);
    if (t0 != 0) {
        *(u8 *)((u8 *)t0 + 0x9) = p0;
    }
}

#pragma thumb reset
