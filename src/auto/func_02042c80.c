/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

extern u8 data_02108134[];
void func_02043208();
void func_02043228();
s32 func_0207576c();
s32 func_02042bb4();

s32 func_02042c80(s32 p0) {
    if (*(u8 *)((u8 *)p0 + 0x2d) == 0) {
        s32 v0;
        if (*(u8 *)((u8 *)p0 + 0x2d) == 0) {
            s32 t1 = func_0207576c(data_02108134, 0x43533350, (u32)func_02043208, (u32)func_02043228);
            if (t1 == 3) {
                *(u8 *)((u8 *)p0 + 0x2c) = 1;
            }
            *(u8 *)((u8 *)p0 + 0x2d) = 1;
            v0 = 1;
        }
        if (*(u8 *)((u8 *)p0 + 0x2d) == 0) {
            s32 v2 = v0;
            if (*(u8 *)((u8 *)p0 + 0x2d) == 0) {
                s32 t3 = func_0207576c(data_02108134, 0x43533350, (u32)func_02043208, (u32)func_02043228);
                if (t3 == 3) {
                    *(u8 *)((u8 *)p0 + 0x2c) = 1;
                }
                *(u8 *)((u8 *)p0 + 0x2d) = 1;
                v2 = 1;
            }
            if (*(u8 *)((u8 *)p0 + 0x2d) == 0) {
                func_02042bb4(p0, v2);
            }
        }
    }
    return *(u8 *)((u8 *)p0 + 0x2c);
}

#pragma thumb reset
