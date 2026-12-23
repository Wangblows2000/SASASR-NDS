/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_0210ec44[];
s32 qr2_register_keyA();
extern u8 data_0210ed10[];
extern u8 data_0210ed04[];
extern u8 data_0210ed5c[];
extern u8 data_0210ec74[];
extern u8 data_0210ec80[];
extern u8 data_0210ed1c[];

void DWCi_RegisterReservedMatchKeys(void) {
    qr2_register_keyA(0x32, data_0210ec44);
    qr2_register_keyA(0x33, data_0210ed10);
    qr2_register_keyA(0x34, data_0210ed04);
    qr2_register_keyA(0x35, data_0210ed5c);
    qr2_register_keyA(0x36, data_0210ec74);
    qr2_register_keyA(0x37, data_0210ec80);
    qr2_register_keyA(0x38, data_0210ed1c);
}

#pragma thumb reset
