/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_021203a0[];
s32 func_0208d098();

void func_0208d0dc(s32 p0) {
    func_0208d098(((*(u32 *)data_021203a0 + 0x610) + ((s32)p0 * 0x30)), ((s32)p0 * 0x30), (*(u32 *)data_021203a0 + 0x610));
}

#pragma thumb reset
