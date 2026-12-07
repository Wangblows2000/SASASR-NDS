/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0208d650();
s32 func_0208dccc();
extern u8 data_02120404[];
s32 func_0208cb60();

void func_0208e3e8(s32 p0, u8 *p1) {
    if (*(u8 *)((u8 *)p1 + 0x11) != 0) {
        func_0208d650(((u8 *)p1 + 0xc));
    }
    func_0208dccc(p1);
    func_0208cb60(*(u32 *)((u8 *)*(u32 *)data_02120404 + ((s32)p0 << 6)), p1);
}

#pragma thumb reset
