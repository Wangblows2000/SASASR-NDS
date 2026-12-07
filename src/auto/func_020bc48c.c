/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_020bb46c();
s32 func_020bb410();
extern u8 data_02121dd8[];
s32 func_020bb42c();
extern u8 data_021222fa[];
s32 func_020bbf54();
s32 func_020bc050();
s32 func_020bba84();
s32 func_020bb4a0();

void func_020bc48c(void) {
    func_020bb46c();
    func_020bb410();
    func_020bb42c(0x44, 0x43, *(u32 *)((u8 *)data_02121dd8 + 0x1c));
    s32 t0 = func_020bbf54(data_021222fa, 7);
    *(u8 *)t0 = 0xff;
    s32 t1 = func_020bc050(0, 0x12c, (t0 + 0x1), ((t0 + 0x1) - (s32)data_021222fa));
    func_020bba84(data_021222fa, (t1 - (s32)data_021222fa));
    func_020bb4a0();
}

#pragma thumb reset
