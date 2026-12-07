/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 func_0204b4c8();
extern u8 data_02108404[];
extern u8 data_02108424[];
s32 func_0204b54c();
s32 func_02038328();
s32 func_02048f14();
extern u8 data_02118470[];
extern u8 data_02108430[];
s32 func_0204b710();

void func_0204af14(void) {
    func_0204b4c8();
    func_0204b54c(data_02108404, data_02108424);
    s32 t0 = func_02038328(0x200);
    s32 v1 = t0;
    if (t0 != 0) {
        s32 t2 = func_02048f14();
        v1 = t2;
    }
    *(u32 *)data_02118470 = v1;
    func_0204b710(data_02108430, 1);
}

#pragma thumb reset
