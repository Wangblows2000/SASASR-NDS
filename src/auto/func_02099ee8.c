/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210ec44[];
s32 func_020b1ee8();
extern u8 data_0210ed10[];
extern u8 data_0210ed04[];
extern u8 data_0210ed5c[];
extern u8 data_0210ec74[];
extern u8 data_0210ec80[];
extern u8 data_0210ed1c[];

void func_02099ee8(void) {
    func_020b1ee8(0x32, data_0210ec44);
    func_020b1ee8(0x33, data_0210ed10);
    func_020b1ee8(0x34, data_0210ed04);
    func_020b1ee8(0x35, data_0210ed5c);
    func_020b1ee8(0x36, data_0210ec74);
    func_020b1ee8(0x37, data_0210ec80);
    func_020b1ee8(0x38, data_0210ed1c);
}

#pragma thumb reset
