#include <nitro/types.h>

#pragma thumb on

extern u8 data_0212417c[];
extern u8 data_0212427c[];
extern u8 data_0212467c[];
extern u8 data_021246bc[];
extern u8 data_021247bc[];
extern u8 data_02124bbc[];
extern u8 data_02124bfc[];
extern u8 data_02124cfc[];
extern u8 data_021250fc[];
void func_020d5040(u16 val, void *dst, u32 size);

void func_020c1614(void) {
    func_020d5040(0xc0, data_0212427c, 0x400);
    func_020d5040(0xc0, data_021247bc, 0x400);
    func_020d5040(0xc0, data_02124cfc, 0x400);
    func_020d5040(0xffff, data_0212417c, 0x100);
    func_020d5040(0xffff, data_021246bc, 0x100);
    func_020d5040(0xffff, data_02124bfc, 0x100);
    func_020d5040(0xffff, data_0212467c, 0x40);
    func_020d5040(0xffff, data_02124bbc, 0x40);
    func_020d5040(0xffff, data_021250fc, 0x40);
}

#pragma thumb reset
